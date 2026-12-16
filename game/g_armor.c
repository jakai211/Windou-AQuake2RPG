#include "g_local.h"

void Cmd_Armor_f(edict_t* ent)
{
    char* name;
    int armor = 0;

    name = gi.argv(1);

    if (!Q_stricmp(name, "helmet"))
        armor = ARMOR_HELMET;
    else if (!Q_stricmp(name, "chestplate"))
        armor = ARMOR_CHESTPLATE;
    else if (!Q_stricmp(name, "leggings"))
        armor = ARMOR_LEGGINGS;
    else if (!Q_stricmp(name, "boots"))
        armor = ARMOR_BOOTS;
    else
    {
        gi.cprintf(ent, PRINT_HIGH, "Invalid armor piece.\n");
        return;
    }

    ent->client->equippedarmor ^= armor;

    gi.cprintf(ent, PRINT_HIGH, "%s %s.\n",
        name,
        (ent->client->equippedarmor & armor)
        ? "equipped" : "unequipped");
}

float ArmorResistance(edict_t* ent)
{
    float resistance = 0;

    if (!ent->client)
        return 0;

    if (ent->client->equippedarmor & ARMOR_HELMET)
        resistance += 0.05f;

    if (ent->client->equippedarmor & ARMOR_CHESTPLATE)
        resistance += 0.15f;

    if (ent->client->equippedarmor & ARMOR_LEGGINGS)
        resistance += 0.10f;

    if (ent->client->equippedarmor & ARMOR_BOOTS)
        resistance += 0.05f;

    return resistance;
}

void Use_FantasyArmor(edict_t* ent, gitem_t* item)
{
    ent->client->equippedarmor ^= item->tag;

    gi.cprintf(ent, PRINT_HIGH, "%s %s\n",
        item->pickup_name,
        (ent->client->equippedarmor & item->tag)
        ? "equipped" : "unequipped");
}