package motosync.security

import com.example.motosync.Protocol

// Compile this harness with Protocol.kt from the applied Android patch.
fun main() {
    check(Protocol.validatedNavigation(1, 200)?.contentEquals(byteArrayOf(1, 200.toByte(), 0)) == true)
    check(Protocol.validatedNavigation(255, 0)?.contentEquals(byteArrayOf(-1, 0, 0)) == true)
    check(Protocol.validatedNavigation(-1, 0) == null)
    check(Protocol.validatedNavigation(256, 0) == null)
    check(Protocol.validatedTestBuzz(3)?.contentEquals(byteArrayOf(3)) == true)
    check(Protocol.validatedTestBuzz(257) == null)
    check(Protocol.encodeStreet("a".repeat(19) + "\u00e9").decodeToString() == "a".repeat(19))
    check(Protocol.encodeTrip(1, 256).contentEquals(byteArrayOf(1, 0, 0, 1, 0, 0)))
    println("Applied Android protocol JVM checks: 8")
}
