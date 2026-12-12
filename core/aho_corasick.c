#include <string.h>
#include "aho_corasick.h"

static unsigned char normalize(unsigned char ch)
{
    if (ch >= 'A' && ch <= 'Z')
        return (unsigned char)(ch - 'A' + 'a');

    return ch;
}

int aho_build(
    AhoCorasick *ac,
    const char *const patterns[],
    size_t count
)
{
    if (ac == NULL ||
        patterns == NULL ||
        count == 0 ||
        count > AHO_MAX_PATTERNS)
    {
        return -1;
    }

    memset(ac, 0, sizeof(*ac));

    ac->state_count = 1;

    for (size_t i = 0; i < count; i++)
    {
        if (patterns[i] == NULL ||
            patterns[i][0] == '\0')
        {
            return -1;
        }

        int state = 0;

        for (const char *p = patterns[i];
             *p != '\0'; p++)
        {
            unsigned char ch =
                normalize((unsigned char)*p);

            if (ac->nodes[state].next[ch] == 0)
            {
                if (ac->state_count >= AHO_MAX_STATES)
                    return -1;

                ac->nodes[state].next[ch] =
                    ac->state_count++;
            }

            state = ac->nodes[state].next[ch];
        }

        ac->nodes[state].output |= UINT64_C(1) << i;
    }

    int queue[AHO_MAX_STATES];

    int front = 0;
    int rear = 0;

    for (int ch = 0; ch < AHO_ALPHABET_SIZE; ch++)
    {
        int child = ac->nodes[0].next[ch];

        if (child != 0)
            queue[rear++] = child;
    }

    while (front < rear)
    {
        int state = queue[front++];

        for (int ch = 0;
             ch < AHO_ALPHABET_SIZE;
             ch++)
        {
            int child =
                ac->nodes[state].next[ch];

            int fallback =
                ac->nodes[
                    ac->nodes[state].failure
                ].next[ch];

            if (child != 0)
            {
                ac->nodes[child].failure =
                    fallback;

                ac->nodes[child].output |=
                    ac->nodes[fallback].output;

                queue[rear++] = child;
            }
            else
            {
                ac->nodes[state].next[ch] =
                    fallback;
            }
        }
    }

    return 0;
}

uint64_t aho_search(
    const AhoCorasick *ac,
    const char *text
)
{
    if (ac == NULL ||
        text == NULL ||
        ac->state_count <= 0)
    {
        return 0;
    }

    int state = 0;

    uint64_t matches = 0;

    while (*text != '\0')
    {
        unsigned char ch =
            normalize((unsigned char)*text++);

        state = ac->nodes[state].next[ch];

        matches |= ac->nodes[state].output;
    }

    return matches;
}