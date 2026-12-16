#include "g_local.h"

void CastSpell(edict_t* ent, const char* name)
{
    const char* spell;

    if (!ent->client || ent->health <= 0)
        return;

    spell = name;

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

    //Leap Spell
    else if (Q_stricmp(spell, "leap") == 0)
    {
        if (ent->client->mana < 15)
        {
            gi.cprintf(ent, PRINT_HIGH, "Not enough mana.\n");
            return;
        }

        if (!ent->groundentity)
        {
            gi.cprintf(ent, PRINT_HIGH, "You must be on the ground.\n");
            return;
        }

        ent->client->mana -= 15;
        ent->velocity[2] = 600;
        ent->groundentity = NULL;

        gi.cprintf(ent, PRINT_HIGH, "Leap activated!\n");
    }

    //Haste Spell
    else if (Q_stricmp(spell, "haste") == 0)
    {
        if (ent->client->mana < 20)
        {
            gi.cprintf(ent, PRINT_HIGH, "Not enough mana.\n");
            return;
        }

        ent->client->mana -= 20;
        if(ent->client->affinity == AFFINITY_AIR)
            ent->client->hasteduration = level.time + 15.0f;
        else
            ent->client->hasteduration = level.time + 10.0f;

        gi.cprintf(ent, PRINT_HIGH, "Haste activated!\n");
    }

    //Telekenesis Spell
    else if (Q_stricmp(spell, "telekinesis") == 0)
    {
        vec3_t start, forward, end;
        trace_t tr;

        if (ent->client->mana < 15)
        {
            gi.cprintf(ent, PRINT_HIGH, "Not enough mana.\n");
            return;
        }

        VectorCopy(ent->s.origin, start);
        start[2] += ent->viewheight;

        AngleVectors(ent->client->v_angle, forward, NULL, NULL);

        VectorMA(start, 512, forward, end);

        tr = gi.trace(start, NULL, NULL, end, ent, MASK_SHOT);

        if (tr.ent && tr.ent->classname && tr.ent->use &&
            Q_stricmp(tr.ent->classname, "func_button") == 0)
        {
            ent->client->mana -= 15;

            tr.ent->use(tr.ent, ent, ent);

            gi.cprintf(ent, PRINT_HIGH, "Telekinesis activated!\n");
        }
        else
        {
            gi.cprintf(ent, PRINT_HIGH, "No valid target.\n");
        }
    }

    // Unknown spell
    else
    {
        gi.cprintf(ent, PRINT_HIGH,
            "Available spells: heal, light, leap, haste, telekinesis\n");
    }
}

void Cmd_Cast_f(edict_t* ent)
{
    CastSpell(ent, gi.argv(1));
}