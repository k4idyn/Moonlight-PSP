#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "input_retry_timing.h"

static void test_wait(uint32_t start, uint32_t scan_cost)
{
    uint32_t now = start;
    unsigned int checks = 0;
    uint32_t delay;
    while ((delay = input_retry_wait_slice_us(start, now)) != 0) {
        assert(delay <= INPUT_RETRY_POLL_US);
        now += delay;
        if (input_retry_wait_slice_us(start, now) != 0) {
            ++checks;
            now += scan_cost;
        }
        assert(checks <= 9);
    }
    assert(now - start >= INPUT_RETRY_HEARTBEAT_US);
    assert(now - start <= INPUT_RETRY_HEARTBEAT_US + scan_cost);
    if (scan_cost == 0) assert(checks == 9);
}

static void test_retry_phase(uint32_t rto)
{
    uint32_t phase;
    for (phase = 0; phase < INPUT_RETRY_HEARTBEAT_US; phase += 1000) {
        uint32_t due = phase + rto;
        uint32_t legacy = ((due + INPUT_RETRY_HEARTBEAT_US - 1) /
                           INPUT_RETRY_HEARTBEAT_US) * INPUT_RETRY_HEARTBEAT_US;
        uint32_t candidate = ((due + INPUT_RETRY_POLL_US - 1) /
                             INPUT_RETRY_POLL_US) * INPUT_RETRY_POLL_US;
        assert(candidate >= due && candidate <= legacy);
        assert(candidate - due < INPUT_RETRY_POLL_US);
    }
}

int main(void)
{
    assert(input_retry_wait_slice_us(0, 99000) == 1000);
    assert(input_retry_wait_slice_us(0, 100000) == 0);
    assert(input_retry_wait_slice_us(0, 101000) == 0);
    test_wait(0, 0);
    test_wait(0, 3000);
    test_wait(UINT32_MAX - 5000U, 0);
    test_wait(UINT32_MAX - 5000U, 3000);
    test_retry_phase(50000);
    test_retry_phase(75000);
    test_retry_phase(300000);
    test_retry_phase(1000000);
    puts("input_retry_timing: PASS");
    return 0;
}
