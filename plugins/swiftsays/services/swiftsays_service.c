#include "swiftsays_service.h"

#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "../animals/animals.h"

const char* randomGreeting()
{
    static const char* greetings[] = {"Ready to build something awesome?",
                                      "Did you commit today?",
                                      "Talk is cheap. Show me the code.",
                                      "Coffee first. Debug later.",
                                      "One more plugin won't hurt...",
                                      "Segmentation faults build character.",
                                      "SwiftShell at your service!",
                                      "May your pointers never be NULL.",
                                      "Keep calm and code on.",
                                      "Hello from Swifty!"};

    static int seeded = 0;

    if (!seeded) {
        srand(time(NULL));
        seeded = 1;
    }

    int count = (int) (sizeof(greetings) / sizeof(greetings[0]));

    return greetings[rand() % count];
}

const char* getAnimal(const char* name)
{
    /* Local table: COW/CAT/... are extern pointers, so it cannot be static. */
    const struct
    {
        const char* name;
        const char* art;
    } animals[] = {
        {"cow", COW}, {"cat", CAT}, {"penguin", PENGUIN}, {"robot", ROBOT}, {"dragon", DRAGON}};

    const char* art = SWIFTY;

    if (name != NULL) {
        size_t count = sizeof(animals) / sizeof(animals[0]);

        for (size_t i = 0; i < count; i++) {
            if (strcmp(name, animals[i].name) == 0) {
                art = animals[i].art;
                break;
            }
        }
    }

    return art;
}
