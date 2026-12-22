#include "sounds.h"

const TagMapping TAG_MAPPINGS[] = {
    {
        UID_TAG_1,
        sizeof(UID_TAG_1),
        TAG_1_SOUND
    },
    {
        UID_TAG_2,
        sizeof(UID_TAG_2),
        TAG_2_SOUND
    },
    {
        UID_TAG_3,
        sizeof(UID_TAG_3),
        TAG_3_SOUND
    }
};

const size_t TAG_MAPPINGS_COUNT =
    sizeof(TAG_MAPPINGS) / sizeof(TAG_MAPPINGS[0]);
