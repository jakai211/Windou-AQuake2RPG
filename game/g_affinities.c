#include "g_local.h"

void ToggleAffinity(edict_t *ent, const char *name)
{
    const char* element;
    int selected;

    if (!ent->client || ent->health <= 0)
        return;

    element = name;

    if (Q_stricmp(element, "fire") == 0)
        selected = AFFINITY_FIRE;
    else if (Q_stricmp(element, "ice") == 0)
        selected = AFFINITY_ICE;
    else if (Q_stricmp(element, "air") == 0)
        selected = AFFINITY_AIR;
    else if (Q_stricmp(element, "earth") == 0)
        selected = AFFINITY_EARTH;
    else if (Q_stricmp(element, "lightning") == 0)
        selected = AFFINITY_LIGHTNING;
    else if (Q_stricmp(element, "none") == 0)
        selected = AFFINITY_NONE;
    else
    {
        gi.cprintf(ent, PRINT_HIGH,
            "Affinities: fire, ice, air, earth, lightning, none\n");
        return;
    }

    // Toggle off if already active
    if (ent->client->affinity == selected ||
        selected == AFFINITY_NONE)
    {
        ent->client->affinity = AFFINITY_NONE;

        gi.cprintf(ent, PRINT_HIGH,
            "Affinity deactivated.\n");
        return;
    }

    if (ent->client->mana <= 0)
    {
        gi.cprintf(ent, PRINT_HIGH,
            "Not enough mana.\n");
        return;
    }

    ent->client->affinity = selected;

    gi.cprintf(ent, PRINT_HIGH,
        "%s affinity activated!\n", element);


}

void Cmd_Affinity_f(edict_t* ent)
{
    ToggleAffinity(ent, gi.argv(1));
}

void AffinityHit(edict_t* attacker, edict_t* target)
{
    edict_t* enemy;
    vec3_t dir;
    vec3_t zero = { 0, 0, 0 };

    if (!attacker || !attacker->client || !target)
        return;

    if (!(target->svflags & SVF_MONSTER))
        return;

    if (target->health <= 0)
        return;

    switch (attacker->client->affinity)
    {
    case AFFINITY_FIRE:

        target->burnduration = level.time + 5.0f;
        target->nextburn = level.time + 1.0f;
        break;

    case AFFINITY_ICE:

        target->iceduration = level.time + 5.0f;
        break;

    case AFFINITY_LIGHTNING:

        enemy = NULL;

        while ((enemy = findradius(enemy,
            target->s.origin, 200)) != NULL)
        {
            if (enemy == target)
                continue;

            if (!(enemy->svflags & SVF_MONSTER))
                continue;

            if (enemy->health <= 0)
                continue;

            if (!CanDamage(enemy, target))
                continue;

            VectorSubtract(enemy->s.origin,
                target->s.origin, dir);

            gi.WriteByte(svc_temp_entity);
            gi.WriteByte(TE_BFG_LASER);
            gi.WritePosition(target->s.origin);
            gi.WritePosition(enemy->s.origin);
            gi.multicast(target->s.origin,
                MULTICAST_PVS);

            T_Damage(enemy, target, attacker,
                dir, enemy->s.origin, zero,
                20, 0, DAMAGE_ENERGY, MOD_UNKNOWN);
        }

        break;
    }
}
void AffinityThink(edict_t* ent)
{
    vec3_t zero = { 0, 0, 0 };

    if (!(ent->svflags & SVF_MONSTER))
        return;

    if (ent->health <= 0)
        return;

    if (ent->burnduration > level.time)
    {
        ent->s.effects |= EF_FLAG1;

        if (level.time >= ent->nextburn)
        {
            ent->nextburn = level.time + 1.0f;

            T_Damage(ent, ent, ent,
                zero, ent->s.origin, zero,
                5, 0, DAMAGE_NO_ARMOR, MOD_UNKNOWN);
        }
    }
    else
    {
        ent->s.effects &= ~EF_FLAG1;
    }

    if (ent->iceduration > level.time)
        ent->s.effects |= EF_FLAG2;
    else
        ent->s.effects &= ~EF_FLAG2;
}