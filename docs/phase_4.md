# Phase 4: Timing Attack

We're going to do something quite different now.. we're gonna look at an example attack to emphasize why we should think deeply about not only what we're doing on the board but also *how* we're doing it.

In the file [src/utilities.cpp](../src/utilities.cpp), there are two definitions for a basic primitive we do a lot: just checking if two arrays are equal! One of them is insecure (see "Caveats" in the `memcmp` [man page](https://man7.org/linux/man-pages/man3/memcmp.3.html)).

This is a pretty fundamental thing of course, to check passwords, permissions, etc. We're going to run a timing attack on this function (`auth_check` in [src/uart.cpp](../src/uart.cpp)) to see why we would prefer one implementation over the other.

## Instructions
1. Read through `time_attack.py`. Make sure you know what it's doing. Note that it's guessing that the character with the longest median time is the one with.
2. Run the script to see the time_attack succeed.
3. Try changing the `memcmp` to the constant time alternative in [src/utilities.cpp](../src/utilities.cpp) and determine if the attack still works.

## Notes:
Notice how in [src/utilities.cpp](../src/utilities.cpp), the memcmp functions have a `delay` in them. This was the cheese way for me to get this attack working 😅. If I didn't have those delays, the variance in the ESP32 UART speeds would throw off the results too much, and we wouldn't be able to guess correctly. This is a bit unfortunate because this also means that the test takes longer and longer to run, the longer the password is.

The attack should take ~7 minutes to complete due to the delay in memcmp.

This is a tricky way to do a timing attack, because you're looking at the UART round-trip time plus memcmp time. Your timing fidelity must be enough in order to see the difference between 1 character being correct and no character being correct. In real-life attacks, you just run a lot more tests, to overcome the variance from the UART or whatever else is going on on the board.