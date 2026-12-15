#include "g_local.h"

void Cmd_Cast_f(edict_t* ent)
{
    char* spell;

    if (!ent->client || ent->health <= 0)
        return;

    spell = gi.argv(1);

    // Heal spell
    if (Q_stricmp(spell, "heal") == 0)
    {
        if (ent->client->mana < 20)
        {
            gi.cprintf(ent, PRINT_HIGH,
                "Not enough mana!\n");
            return;
        }

        if (ent->health >= ent->max_health)
        {
            gi.cprintf(ent, PRINT_HIGH,
                "Health is already full!\n");
            return;
        }

        ent->client->mana -= 20;
        ent->health += 25;

        if (ent->health > ent->max_health)
            ent->health = ent->max_health;

        gi.cprintf(ent, PRINT_HIGH,
            "Heal cast! Mana: %.0f/%.0f\n",
            ent->client->mana,
            ent->client->max_mana);
    }

    // Light spell
    else if (Q_stricmp(spell, "light") == 0)
    {
        if (ent->client->mana < 10)
        {
            gi.cprintf(ent, PRINT_HIGH,
                "Not enough mana!\n");
            return;
        }

        ent->client->mana -= 10;
        ent->client->lightduration = level.time + 30.0f;

        gi.cprintf(ent, PRINT_HIGH,
            "Light cast! Mana: %.0f/%.0f\n",
            ent->client->mana,
            ent->client->max_mana);
    }

    // Unknown spell
    else
    {
        gi.cprintf(ent, PRINT_HIGH,
            "Unknown spell. Type fantasyhelp.\n");
    }
}