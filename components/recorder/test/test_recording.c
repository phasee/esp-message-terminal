#include <stdio.h>
#include <assert.h>
#include <string.h>
#include "recording.h"

void test_start_recording(void) {
    Recording *rec = start_recording();

    assert(rec != NULL);
    assert(rec->state == RECORDING);
    assert(rec->length == 0);

    destroy_recording(rec);

    printf("✓ test_start_recording passed\n");
}

int main(void) {
    printf("Running recorder tests...\n\n");
    test_start_recording();
    printf("\nAll tests passed!\n");
    return 0;
}
