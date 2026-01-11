#include "recording.h"
#include <stdlib.h>
#include <stdio.h>

Recording* start_recording(void) {
    Recording *rec = malloc(sizeof(*rec));

    if (!rec) {
        return NULL;
    }

    rec->state = RECORDING;
    rec->message = malloc(1);
    rec->length = 0;

    if (!rec->message) {
        free(rec);
        return NULL;
    }

    rec->message[0] = NULL_TERMINATOR;

    return rec;
};

void record(Recording *recording, char value) {
    if (!recording || recording->state != RECORDING) {
        return;
    }

    char *new_message = realloc(recording->message, recording->length + 2);

    if (!new_message) {
        return;
    }

    recording->message = new_message;
    recording->message[recording->length] = value;
    recording->length++;
    recording->message[recording->length] = NULL_TERMINATOR;
}

void end_recording(Recording *recording) {
    if (!recording) {
        return;
    }

    recording->state = RECORDED;
}

void destroy_recording(Recording *recording) {
    if (!recording) {
        return;
    }

    free(recording->message);
    free(recording);
}
