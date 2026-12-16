#include "g_local.h"

static void ToggleRing(edict_t* ent, int ring)
{
    ent->client->rings ^= ring;

    if (ring == RING_VITALITY)
    {
        if (ent->client->rings & RING_VITALITY)
        {
            ent->max_health += 25;
        }
        else
        {
            ent->max_health -= 25;

            if (ent->health > ent->max_health)
                ent->health = ent->max_health;
        }
    }
}

void Cmd_Ring_f(edict_t* ent)
{
    char* name = gi.argv(1);
    int ring = 0;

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

    ToggleRing(ent, ring);
}

void Use_FantasyRing(edict_t* ent, gitem_t* item)
{
    ToggleRing(ent, item->tag);

    gi.cprintf(ent, PRINT_HIGH, "%s %s\n",
        item->pickup_name,
        (ent->client->rings & item->tag)
        ? "equipped" : "unequipped");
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