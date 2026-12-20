# esp32cbm roadmap

Proposed work in priority order. See [Development](README.md#development) for the current project.

3. **Check 40- and 80-column use on the Tab5.** Use a physical keyboard in C128
   BASIC and CP/M, switch the displayed output, and check a 40-column SID tone
   on the speaker. Record which keyboard paths were exercised and verify that
   changing output leaves the mounted disk and guest session intact.

4. **Trace the Hessian IEC fast-loader stall.** Done (2026-12-20, host):
   found two cycle-boundary races in `components/cbm/drive.c` during
   Hessian's 8-cycle/pair 2-bit IEC transfer:
   - `via1_in()` did not advance `follow_computer(d)` mid-instruction,
     leaving `d->clk`/`d->data` stale during `BIT $1800`;
   - `drives_run()` could overshoot `target` by 1–3 cycles while finishing
     `STA $1800`, and both CIA2 (`iec_computer_out()`) and VIA1 (`via1_out()`)
     stamped writes at the start rather than the falling φ2 end (`+ 1`) of
     the write cycle, causing the C64's `LDA/EOR $DD00` to sample the next
     bit-pair 1 cycle early (`>> 2` corruption).
   Fixed by calling `follow_computer(d)` in `via1_in()`, recording
   `(pb1_prev, pb1_time)` on VIA1 Port B writes (`drive_pb1_at()`), and
   stamping CIA2/VIA1 bus writes at `cycle + 1`. Verified `hessian.d64`
   boots straight to the *Hessian* title screen and into gameplay with its
   default fast-loader (no Space fallback), and verified normal KERNAL
   `LOAD "$",8`. Left: re-check on MaTouch hardware.
