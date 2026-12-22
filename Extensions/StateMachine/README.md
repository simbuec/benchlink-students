# Non-blocking state machine
After module 04, use a fresh copy of the module 02 button circuit with no IR sensor. Install this folder's two files manually using student page 3. Press, hold and release the switch. Each stable press should toggle the LED once regardless of the hold time.

Follow IDLE → CHECK_PRESS → HELD → CHECK_RELEASE → IDLE. A bounce takes the state back to the last stable condition. No delay holds up the rest of the loop. Set a watch on state, then replace 30 with 300 at both transitions and demonstrate a rejected short press. Add a serial heartbeat every second outside the switch to demonstrate that the foreground stays responsive.
