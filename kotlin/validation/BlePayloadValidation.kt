package motosync.security

import java.nio.ByteBuffer
import java.nio.charset.CharacterCodingException

enum class BlePayloadKind {
    Navigation, Street, VibrationStrength, TestBuzz, Trip, Fuel, Battery, Unsupported
}

enum class BlePayloadError {
    None, InvalidLength, InvalidEnum, OutOfRange, InvalidText, UnsupportedKind, InvalidConfiguration
}

data class BleValidationOptions(
    val fuelMaxBytes: Int = Int.MAX_VALUE,
    val batteryMaxBytes: Int = Int.MAX_VALUE,
    val rejectAsciiControls: Boolean = true,
)

/** One saturating counter per input rejection reason. Stores no payload data. */
class BleRejectionCounters {
    private val counts = IntArray(BlePayloadError.entries.size)

    fun count(reason: BlePayloadError): Int = counts[reason.ordinal]

    internal fun record(reason: BlePayloadError) {
        if (reason != BlePayloadError.None && reason != BlePayloadError.InvalidConfiguration &&
            counts[reason.ordinal] < MAXIMUM
        ) {
            counts[reason.ordinal]++
        }
    }

    companion object {
        const val MAXIMUM = 65535
    }
}

object BlePayloadValidation {
    /** Dispatch or update accepted state only on None. Fuel byte 255 means a sensor fault. */
    fun validate(
        kind: BlePayloadKind,
        bytes: ByteArray,
        options: BleValidationOptions = BleValidationOptions(),
        counters: BleRejectionCounters? = null,
    ): BlePayloadError {
        val result = checkPayload(kind, bytes, options)
        counters?.record(result)
        return result
    }

    private fun checkPayload(
        kind: BlePayloadKind,
        bytes: ByteArray,
        options: BleValidationOptions,
    ): BlePayloadError {
        val minSize = when (kind) {
            BlePayloadKind.Navigation, BlePayloadKind.Fuel -> 3
            BlePayloadKind.Street -> 0
            BlePayloadKind.VibrationStrength, BlePayloadKind.TestBuzz -> 1
            BlePayloadKind.Trip -> 6
            BlePayloadKind.Battery -> 2
            BlePayloadKind.Unsupported -> return BlePayloadError.UnsupportedKind
        }
        val maxSize = when (kind) {
            BlePayloadKind.Street -> 20
            BlePayloadKind.Fuel -> options.fuelMaxBytes
            BlePayloadKind.Battery -> options.batteryMaxBytes
            else -> minSize
        }
        if (maxSize < minSize) return BlePayloadError.InvalidConfiguration
        if (bytes.size < minSize || bytes.size > maxSize) return BlePayloadError.InvalidLength

        return when (kind) {
            BlePayloadKind.Navigation ->
                if (unsigned(bytes[0]) in 0..5 || unsigned(bytes[0]) == 255) BlePayloadError.None
                else BlePayloadError.InvalidEnum
            BlePayloadKind.Street ->
                if (validStreet(bytes, options.rejectAsciiControls)) BlePayloadError.None
                else BlePayloadError.InvalidText
            BlePayloadKind.VibrationStrength ->
                if (unsigned(bytes[0]) <= 100) BlePayloadError.None else BlePayloadError.OutOfRange
            BlePayloadKind.TestBuzz ->
                if (unsigned(bytes[0]) in 1..3) BlePayloadError.None else BlePayloadError.InvalidEnum
            BlePayloadKind.Trip ->
                if (bytes[5] >= 0) BlePayloadError.None else BlePayloadError.OutOfRange
            BlePayloadKind.Fuel ->
                if (unsigned(bytes[0]) <= 100 || unsigned(bytes[0]) == 255) BlePayloadError.None
                else BlePayloadError.OutOfRange
            BlePayloadKind.Battery -> BlePayloadError.None
            BlePayloadKind.Unsupported -> BlePayloadError.UnsupportedKind
        }
    }

    private fun unsigned(byte: Byte): Int = byte.toInt() and 0xff

    private fun validStreet(bytes: ByteArray, rejectAsciiControls: Boolean): Boolean {
        if (rejectAsciiControls && bytes.any { unsigned(it) < 0x20 || it == 0x7f.toByte() }) return false
        return try {
            Charsets.UTF_8.newDecoder().decode(ByteBuffer.wrap(bytes))
            true
        } catch (_: CharacterCodingException) {
            false
        }
    }
}
