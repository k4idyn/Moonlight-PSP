#ifndef INPUT_RETRY_TIMING_H
#define INPUT_RETRY_TIMING_H

#include <stdint.h>

#define INPUT_RETRY_HEARTBEAT_US 100000U
#define INPUT_RETRY_POLL_US       10000U

/* Bound a sleep to the next input retry check or the original heartbeat.
 * Unsigned subtraction handles the PSP's 32-bit microsecond clock wrapping. */
static inline uint32_t input_retry_wait_slice_us(uint32_t start, uint32_t now)
{
    uint32_t elapsed = now - start;
    uint32_t remaining;
    if (elapsed >= INPUT_RETRY_HEARTBEAT_US) return 0;
    remaining = INPUT_RETRY_HEARTBEAT_US - elapsed;
    return remaining < INPUT_RETRY_POLL_US ? remaining : INPUT_RETRY_POLL_US;
}

#endif
