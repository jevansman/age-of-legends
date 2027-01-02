#include "battle_main.h"

const enum Item poolItemClauseExclusions[] =
{
    ITEM_ORAN_BERRY,
    ITEM_SITRUS_BERRY,
};

const struct PoolRules defaultPoolRules =
{
    .speciesClause = B_POOL_RULE_SPECIES_CLAUSE,
    .excludeForms = B_POOL_RULE_EXCLUDE_FORMS,
    .itemClause = B_POOL_RULE_ITEM_CLAUSE,
    .itemClauseExclusions = B_POOL_RULES_USE_ITEM_EXCLUSIONS,
    .megaStoneClause = B_POOL_RULE_MEGA_STONE_CLAUSE,
    .zCrystalClause = B_POOL_RULE_Z_CRYSTAL_CLAUSE,
};

const struct PoolRules gPoolRulesetsList[] = {
    [POOL_RULESET_BASIC] = {
        .speciesClause = B_POOL_RULE_SPECIES_CLAUSE,
        .excludeForms = B_POOL_RULE_EXCLUDE_FORMS,
        .itemClause = B_POOL_RULE_ITEM_CLAUSE,
        .itemClauseExclusions = B_POOL_RULES_USE_ITEM_EXCLUSIONS,
        .megaStoneClause = B_POOL_RULE_MEGA_STONE_CLAUSE,
        .zCrystalClause = B_POOL_RULE_Z_CRYSTAL_CLAUSE,
        .tagMaxMembers[POOL_TAG_LEAD] = 1,
        .tagMaxMembers[POOL_TAG_ACE] = 1,
    },
    [POOL_RULESET_DOUBLES] = {
        .speciesClause = B_POOL_RULE_SPECIES_CLAUSE,
        .excludeForms = B_POOL_RULE_EXCLUDE_FORMS,
        .itemClause = B_POOL_RULE_ITEM_CLAUSE,
        .itemClauseExclusions = B_POOL_RULES_USE_ITEM_EXCLUSIONS,
        .megaStoneClause = B_POOL_RULE_MEGA_STONE_CLAUSE,
        .zCrystalClause = B_POOL_RULE_Z_CRYSTAL_CLAUSE,
        .tagMaxMembers[POOL_TAG_LEAD] = 2,
        .tagMaxMembers[POOL_TAG_ACE] = 2,
    },
    [POOL_RULESET_WEATHER_SINGLES] = {
        .speciesClause = B_POOL_RULE_SPECIES_CLAUSE,
        .excludeForms = B_POOL_RULE_EXCLUDE_FORMS,
        .itemClause = B_POOL_RULE_ITEM_CLAUSE,
        .itemClauseExclusions = B_POOL_RULES_USE_ITEM_EXCLUSIONS,
        .megaStoneClause = B_POOL_RULE_MEGA_STONE_CLAUSE,
        .zCrystalClause = B_POOL_RULE_Z_CRYSTAL_CLAUSE,
        .tagMaxMembers[POOL_TAG_LEAD] = 1,
        .tagMaxMembers[POOL_TAG_ACE] = 1,
        .tagMaxMembers[POOL_TAG_WEATHER_SETTER] = 1,
        .tagRequired[POOL_TAG_WEATHER_SETTER] = TRUE,
        .tagMaxMembers[POOL_TAG_WEATHER_ABUSER] = POOL_MEMBER_COUNT_UNLIMITED,
        .tagRequired[POOL_TAG_WEATHER_ABUSER] = TRUE,
    },
    [POOL_RULESET_WEATHER_DOUBLES] = {
        .speciesClause = B_POOL_RULE_SPECIES_CLAUSE,
        .excludeForms = B_POOL_RULE_EXCLUDE_FORMS,
        .itemClause = B_POOL_RULE_ITEM_CLAUSE,
        .itemClauseExclusions = B_POOL_RULES_USE_ITEM_EXCLUSIONS,
        .megaStoneClause = B_POOL_RULE_MEGA_STONE_CLAUSE,
        .zCrystalClause = B_POOL_RULE_Z_CRYSTAL_CLAUSE,
        .tagMaxMembers[POOL_TAG_LEAD] = 2,
        .tagMaxMembers[POOL_TAG_ACE] = 2,
        .tagMaxMembers[POOL_TAG_WEATHER_SETTER] = 1,
        .tagRequired[POOL_TAG_WEATHER_SETTER] = TRUE,
        .tagMaxMembers[POOL_TAG_WEATHER_ABUSER] = POOL_MEMBER_COUNT_UNLIMITED,
        .tagRequired[POOL_TAG_WEATHER_ABUSER] = TRUE,
    },
    [POOL_RULESET_SUPPORT_DOUBLES] = {
        .speciesClause = B_POOL_RULE_SPECIES_CLAUSE,
        .excludeForms = B_POOL_RULE_EXCLUDE_FORMS,
        .itemClause = B_POOL_RULE_ITEM_CLAUSE,
        .itemClauseExclusions = B_POOL_RULES_USE_ITEM_EXCLUSIONS,
        .megaStoneClause = B_POOL_RULE_MEGA_STONE_CLAUSE,
        .zCrystalClause = B_POOL_RULE_Z_CRYSTAL_CLAUSE,
        .tagMaxMembers[POOL_TAG_LEAD] = 2,
        .tagMaxMembers[POOL_TAG_ACE] = 2,
        .tagMaxMembers[POOL_TAG_SUPPORT] = 1,
        .tagRequired[POOL_TAG_SUPPORT] = TRUE,
    },
    // Age of Legends: Red on Mt. Silver. One of each role, no repeated species, primary types or held items (berries may repeat).
    [POOL_RULESET_AOL_RED] = {
        .speciesClause = TRUE,
        .excludeForms = FALSE,
        .primaryTypeClause = TRUE,
        .aceFirst = TRUE,
        .itemClause = TRUE,
        .itemClauseExclusions = FALSE,
        .tagMaxMembers[POOL_TAG_LEAD] = 1,
        .tagMaxMembers[POOL_TAG_ACE] = 1,
        .tagMaxMembers[POOL_TAG_SUPPORT] = 1,
        .tagRequired[POOL_TAG_SUPPORT] = TRUE,
        .tagMaxMembers[POOL_TAG_TAG6] = 1,
        .tagRequired[POOL_TAG_TAG6] = TRUE,
        .tagMaxMembers[POOL_TAG_TAG7] = 1,
        .tagRequired[POOL_TAG_TAG7] = TRUE,
        .tagMaxMembers[POOL_TAG_TAG8] = 1,
        .tagRequired[POOL_TAG_TAG8] = TRUE,
    },
    // Age of Legends test 121: Blue's random teams. BLASTOISE is the only Ace, so it's always
    // in (last); the other five are Blue (games) and Gary (anime) Pokemon with no repeated primary types.
    [POOL_RULESET_AOL_BLUE] = {
        .speciesClause = TRUE,
        .excludeForms = FALSE,
        .primaryTypeClause = TRUE,
        .aceFirst = TRUE,
        .itemClause = FALSE,
        .itemClauseExclusions = FALSE,
        .tagMaxMembers[POOL_TAG_ACE] = 1,
        .tagRequired[POOL_TAG_ACE] = TRUE,
    },
    // Age of Legends test 152: rematches. Six drawn from everything the character owns, the ace always
    // (last), no repeated species, no repeated held items (Sitrus/Oran may repeat).
    [POOL_RULESET_AOL_REMATCH] = {
        .speciesClause = TRUE,
        .excludeForms = FALSE,
        .primaryTypeClause = FALSE,
        .aceFirst = TRUE,
        .itemClause = TRUE,
        .itemClauseExclusions = TRUE,
        .tagMaxMembers[POOL_TAG_ACE] = 1,
        .tagRequired[POOL_TAG_ACE] = TRUE,
    },
    // Age of Legends test 157: "every pokemon in there arsonal to be featured on at least 1 team".
    // The clauses are checked when the lists are built (tools/aol157); here a whole team is taken as written.
    [POOL_RULESET_AOL_TEAMS] = {
        .speciesClause = FALSE,
        .aceFirst = FALSE,
    },
    [POOL_RULESET_AOL_REMATCH_DOUBLES] = {
        .speciesClause = TRUE,
        .excludeForms = FALSE,
        .primaryTypeClause = FALSE,
        .aceFirst = FALSE,
        .itemClause = TRUE,
        .itemClauseExclusions = TRUE,
        .tagMaxMembers[POOL_TAG_ACE] = 2,
        .tagRequired[POOL_TAG_ACE] = TRUE,
    },
};
