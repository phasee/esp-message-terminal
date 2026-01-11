#include <stddef.h>

#define NULL_TERMINATOR '\0';

typedef enum {
    RECORDING,
    RECORDED
} RecorderState;

typedef struct {
    RecorderState state;
    char *message;
    size_t length;
} Recording;

Recording* start_recording(void);

void record(Recording *recording, char value);

void end_recording(Recording *recording);

void destroy_recording(Recording *recording);
