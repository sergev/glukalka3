#define errors    (-1)
#define no_errors 0

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wdeprecated-declarations"
#include <OpenAL/al.h>
#include <OpenAL/alc.h>

int nerr;
ALCdevice *dev  = NULL;
ALCcontext *ctx = NULL;

#define CASE_RETURN(err) \
    case (err):          \
        return "##err"
const char *al_err_str(ALenum err)
{
    switch (err) {
        CASE_RETURN(AL_NO_ERROR);
        CASE_RETURN(AL_INVALID_NAME);
        CASE_RETURN(AL_INVALID_ENUM);
        CASE_RETURN(AL_INVALID_VALUE);
        CASE_RETURN(AL_INVALID_OPERATION);
        CASE_RETURN(AL_OUT_OF_MEMORY);
    }
    return "unknown";
}
#undef CASE_RETURN

#define __al_check_error(file, line)                                                     \
    do {                                                                                 \
        ALenum err = alGetError();                                                       \
        nerr       = err;                                                                \
        for (; err != AL_NO_ERROR; err = alGetError()) {                                 \
            std::cerr << "AL Error " << al_err_str(err) << " at " << file << ":" << line \
                      << std::endl;                                                      \
        }                                                                                \
    } while (0)

#define al_check_error() __al_check_error(__FILE__, __LINE__)

#define NUM_BUFFERS 2

ALuint src              = 0;
ALuint buf[NUM_BUFFERS] = { 0 };

#define array_size 882 * 4 * 20
char array[array_size];
int array_pos = 0;
char array2[NUM_BUFFERS][array_size];

int init_card(char *audio_fil_name);

void play(char *Buffer, int Len)
{
    ALint current_playing_state;
    int pos;

    memcpy(&array[array_pos], Buffer, Len);
    array_pos += Len;

    if (array_pos < 882 * 4 * 1)
        return;

    alGetSourcei(src, AL_BUFFERS_QUEUED, &pos);

    // printf ("q = %d len =%d\n", pos, Len);

    if (pos > 10) {
        alSourceStop(src);
        alDeleteSources(1, &src);
        alDeleteBuffers(NUM_BUFFERS, buf);
        alcMakeContextCurrent(NULL);
        alcDestroyContext(ctx);
        alcCloseDevice(dev);

        init_card("");
    }

    for (int i = 0; i < NUM_BUFFERS; i++) {
        if (buf[i]) {
            alSourceUnqueueBuffers(src, 1, &buf[i]);
            al_check_error();

            alDeleteBuffers(1, &buf[i]);
            al_check_error();
        }

        alGenBuffers(1, &buf[i]);
        al_check_error();

        memcpy(array2[i], array, array_pos);
        alBufferData(buf[i], AL_FORMAT_STEREO16, array2[i], array_pos, 44100);
        al_check_error();

        //    printf ("i = %d, pos=%d counter = %d\n", i, array_pos/(882*4), first);

        array_pos = 0;

        alSourceQueueBuffers(src, 1, &buf[i]);
        al_check_error();

        alGetSourcei(src, AL_SOURCE_STATE, &current_playing_state);
        al_check_error();

        if (AL_PLAYING != current_playing_state) {
            alSourcePlay(src);
            al_check_error();
        }

        break;
    }
}

char device_name[100] = { 0 };

int init_card(char *)
{
    const char *defname = alcGetString(NULL, ALC_DEFAULT_DEVICE_SPECIFIER);
    // std::cout << "Default device: " << defname << std::endl;

    strcpy(device_name, defname);

    dev = alcOpenDevice(defname);
    ctx = alcCreateContext(dev, NULL);
    alcMakeContextCurrent(ctx);

    alGenSources(1, &src);
    al_check_error();

    /*
    alGenBuffers(NUM_BUFFERS, buf);
    al_check_error();
    */

    /* Create buffer to store samples */

    return no_errors;
}

#define MAXCARDS 20
char ***cardslist = 0;

char ***cards_list(void)
{
    if (cardslist)
        free(cardslist);

    cardslist = (char ***)malloc(MAXCARDS * sizeof(char **));

    for (int i = 0; i < MAXCARDS; i++)
        cardslist[i] = (char **)malloc(2 * sizeof(char *));

    for (int i = 0; i < MAXCARDS; i++) {
        for (int j = 0; j < 2; j++) {
            cardslist[i][j] = (char *)malloc(101 * sizeof(char));
            memset(cardslist[i][j], 0, 100);
        }
    }

    snprintf(cardslist[0][0], 100, "%s", device_name);
    snprintf(cardslist[0][1], 100, "%s", device_name);

    return (cardslist);
}

#pragma clang diagnostic pop