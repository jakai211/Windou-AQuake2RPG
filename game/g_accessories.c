#include "g_local.h"

void Cmd_Ring_f(edict_t* ent)
{
    char* name;
    int ring = 0;

    name = gi.argv(1);

    if (!Q_stricmp(name, "vitality"))
        ring = RING_VITALITY;
    else if (!Q_stricmp(name, "protection"))
        ring = RING_PROTECTION;
    else if (!Q_stricmp(name, "regeneration"))
        ring = RING_REGENERATION;
    else if (!Q_stricmp(name, "swiftness"))
        ring = RING_SWIFTNESS;
    else if (!Q_stricmp(name, "wisdom"))
        ring = RING_WISDOM;
    else
    {
        gi.cprintf(ent, PRINT_HIGH, "Invalid ring.\n");
        return;
    }

    ent->client->rings ^= ring;

    if (ring == RING_VITALITY)
    {
        if (ent->client->rings & RING_VITALITY)
        {
            ent->max_health += 25;
            ent->health += 25;
        }
        else
        {
            ent->max_health -= 25;

            if (ent->health > ent->max_health)
                ent->health = ent->max_health;
        }

        ent->client->pers.max_health = ent->max_health;
    }

    gi.cprintf(ent, PRINT_HIGH, "%s ring %s.\n",
        name,
        (ent->client->rings & ring) ? "equipped" : "unequipped");
}

void AccessoryThink(edict_t* ent)
{
    if (!ent->client || ent->health <= 0)
        return;

    if (ent->client->rings & RING_REGENERATION)
    {
        if (level.time >= ent->client->nextheal)
        {
            ent->client->nextheal = level.time + 1;

            if (ent->health < ent->max_health)
            {
                ent->health += 2;

                if (ent->health > ent->max_health)
                    ent->health = ent->max_health;
            }
        }
    }
}