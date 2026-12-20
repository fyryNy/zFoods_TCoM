#pragma once

namespace foods
{
    struct Dish
    {
        const char* item;
        const char* eaten;
        const char* jil;
        const char* name;
    };

    inline constexpr Dish dishes[] =
    {
        {"ITFO_APPLEPIE", "meal_applepie_checkbonus", "nob_checkmeal_applepie", "mealname_applepie"},
        {"ITFO_APPLE_TART", "meal_apple_tart_checkbonus", "", "foodname_apple_tart"},
        {"ITFO_BANANA_TART", "meal_banana_tart_checkbonus", "", "foodname_banana_tart"},
        {"ITFO_BATSTEW", "meal_batstew_checkbonus", "", "foodname_batstew"},
        {"ITFO_BEARSTEW", "meal_bearstew_checkbonus", "nob_checkmeal_bearstew", "mealname_bearstew"},
        {"ITFO_BEERBREAD", "meal_beerbread_checkbonus", "nob_checkmeal_beerbread", "mealname_beerbread"},
        {"ITFO_BEERFISH", "meal_beerfish_checkbonus", "nob_checkmeal_beerfish", "mealname_beerfish"},
        {"ITFO_BERRYCOMPOTE", "meal_berrycompote_checkbonus", "nob_checkmeal_berrycompote", "mealname_berrycompote"},
        {"ITFO_BERRYJAM", "meal_berryjam_checkbonus", "nob_checkmeal_berryjam", "mealname_berryjam"},
        {"ITFO_BERRY_TART", "meal_berrytart_checkbonus", "", "foodname_berry_tart"},
        {"ITFO_BLUESTEW", "meal_bluestew_checkbonus", "", "foodname_bluestew"},
        {"ITFO_BOARSTEW", "meal_boarstew_checkbonus", "nob_checkmeal_boarstew", "mealname_boarstew"},
        {"ITFO_BREADSOUP", "meal_breadsoup_checkbonus", "nob_checkmeal_breadsoup", "mealname_breadsoup"},
        {"ITFO_CABBAGESOUP", "meal_cabbagesoup_checkbonus", "nob_checkmeal_cabbagesoup", "mealname_cabbagesoup"},
        {"ITFO_CARROT_TART", "meal_carrot_tart_checkbonus", "", "foodname_carrot_tart"},
        {"ITFO_DEXDUMPLINGS", "meal_dexdumplings_checkbonus", "", "mealname_dexdumplings"},
        {"ITFO_DRYFRUITCOMPOTE", "meal_dryfruitcompote_checkbonus", "nob_checkmeal_dryfruitcompote", "mealname_dryfruitcompote"},
        {"ITFO_ERNESTO_APPLE_TINCTURE", "meal_ernestoatincture_checkbonus", "", "mealname_ernestoatincture"},
        {"ITFO_ERNESTO_MANA_TINCTURE", "meal_ernestohtincture_checkbonus", "", "mealname_ernestohtincture"},
        {"ITFO_ERNESTO_RASPBERRY_TINCTURE", "meal_ernestortincture_checkbonus", "", "mealname_ernestortincture"},
        {"ITFO_EXOTICDESSERT", "meal_exoticdessert_checkbonus", "nob_checkmeal_exoticdessert", "mealname_exoticdessert"},
        {"ITFO_FATSTEW", "meal_fatstew_checkbonus", "nob_checkmeal_fatstew", "mealname_fatstew"},
        {"ITFO_FISHCOTLET", "meal_fishcotlet_checkbonus", "nob_checkmeal_fishcotlet", "mealname_fishcotlet"},
        {"ITFO_FISHFILLETPERM", "meal_fishfilletperm_checkbonus", "", "mealname_fishfilletperm"},
        {"ITFO_FISHPOT", "meal_fishpot_checkbonus", "nob_checkmeal_fishpot", "mealname_fishpot"},
        {"ITFO_FISHVINEGAR", "meal_fishvinegar_checkbonus", "nob_checkmeal_fishvinegar", "mealname_fishvinegar"},
        {"ITFO_FLAMETHORN_TART", "meal_flamethorn_tart_checkbonus", "", "foodname_flamethorn_tart"},
        {"ITFO_FRIEDFISHSKINS", "meal_friedfishskins_checkbonus", "nob_checkmeal_friedfishskins", "mealname_friedfishskins"},
        {"ITFO_GRAPEJUICE", "meal_grapejuice_checkbonus", "nob_checkmeal_grapejuice", "mealname_grapejuice"},
        {"ITFO_GRAPE_TART", "meal_grapetart_checkbonus", "", "foodname_grape_tart"},
        {"ITFO_HERBFISHSOUP", "meal_herbfishsoup_checkbonus", "nob_checkmeal_herbfishsoup", "mealname_herbfishsoup"},
        {"ITFO_HERBMUSHROOMBREWING", "meal_herbmushroombrewing_checkbonus", "nob_checkmeal_herbmushroombrewing", "mealname_herbmushroombrewing"},
        {"ITFO_HERBSTEW", "meal_herbstew_checkbonus", "nob_checkmeal_herbstew", "mealname_herbstew"},
        {"ITFO_HONEYCOOKIES", "meal_honeycookies_checkbonus", "nob_checkmeal_honeycookies", "mealname_honeycookies"},
        {"ITFO_HUNTERSPECIAL", "meal_hunterspecial_checkbonus", "nob_checkmeal_hunterspecial", "mealname_hunterspecial"},
        {"ITFO_LEMON_TART", "meal_lemon_tart_checkbonus", "", "foodname_lemon_tart"},
        {"ITFO_MANAPERMSOUP", "meal_manapermsoup_checkbonus", "", "mealname_manapermsoup"},
        {"ITFO_MARTHAEGGS", "meal_marthaeggs_checkbonus", "nob_checkmeal_marthaeggs", "mealname_marthaeggs"},
        {"ITFO_MARTHSOUP", "meal_marthsoup1_checkbonus", "", "itemname_itfo_marthsoup"},
        {"ITFO_MARTHSOUP2", "meal_marthsoup2_checkbonus", "", "itemname_itfo_marthsoup2"},
        {"ITFO_MARTHSOUP3", "meal_marthsoup3_checkbonus", "nob_checkmeal_marthastew", "mealname_marthastew"},
        {"ITFO_MARTHSOUP4", "meal_marthsoup4_checkbonus", "", "mealname_marthastew_str"},
        {"ITFO_MEATANDBREAD", "meal_meatandbread_checkbonus", "nob_checkmeal_meatandbread", "mealname_meatandbread"},
        {"ITFO_MEATANDCHEESE", "meal_meatandcheese_checkbonus", "nob_checkmeal_meatandcheese", "mealname_meatandcheese"},
        {"ITFO_MEATMISHMASH", "meal_meatmishmash_checkbonus", "nob_checkmeal_meatmishmash", "mealname_meatmishmash"},
        {"ITFO_MEATPACKS", "meal_meatpacks_checkbonus", "nob_checkmeal_meatpacks", "mealname_meatpacks"},
        {"ITFO_MEAT_TART", "meal_meat_tart_checkbonus", "", "foodname_meat_tart"},
        {"ITFO_MELON_TART", "meal_melon_tart_checkbonus", "", "foodname_melon_tart"},
        {"ITFO_MULLEDWISP", "meal_mulledwisp_checkbonus", "nob_checkmeal_mulledwisp", "mealname_mulledwisp"},
        {"ITFO_MUSHROOMCOTLET", "meal_mushroomcotlet_checkbonus", "nob_checkmeal_mushroomcotlet", "mealname_mushroomcotlet"},
        {"ITFO_MUSHROOMSOUP", "meal_mushroomsoup_checkbonus", "nob_checkmeal_mushroomsoup", "mealname_mushroomsoup"},
        {"ITFO_MUSHROOMSTEW", "meal_mushroomstew_checkbonus", "nob_checkmeal_mushroomstew", "mealname_mushroomstew"},
        {"ITFO_ORANGE_TART", "meal_orange_tart_checkbonus", "", "foodname_orange_tart"},
        {"ITFO_PARSLEY_TART", "meal_parsley_tart_checkbonus", "", "foodname_parsley_tart"},
        {"ITFO_PEAR_TART", "meal_pear_tart_checkbonus", "", "foodname_pear_tart"},
        {"ITFO_PICKLEDBEET", "meal_pickledbeet_checkbonus", "nob_checkmeal_pickledbeet", "mealname_pickledbeet"},
        {"ITFO_PICKLEDMUSHROOMS", "meal_pickledmushrooms_checkbonus", "nob_checkmeal_pickledmushrooms", "mealname_pickledmushrooms"},
        {"ITFO_POORAPPLEPIE", "meal_poorapplepie_checkbonus", "nob_checkmeal_poorapplepie", "mealname_poorapplepie"},
        {"ITFO_POORBROTH", "meal_poorbroth_checkbonus", "nob_checkmeal_poorbroth", "mealname_poorbroth"},
        {"ITFO_POOREGGS", "meal_pooreggs_checkbonus", "nob_checkmeal_pooreggs", "mealname_pooreggs"},
        {"ITFO_POORPATE", "meal_poorpate_checkbonus", "nob_checkmeal_poorpate", "mealname_poorpate"},
        {"ITFO_PUMPKINCOMPOTE", "meal_pumpkincompote_checkbonus", "nob_checkmeal_pumpkincompote", "mealname_pumpkincompote"},
        {"ITFO_PUMPKIN_PIE", "meal_pumpkinpie_checkbonus", "", "foodname_pumpkin_pie"},
        {"ITFO_PUMPKIN_TART", "meal_pumpkintart_checkbonus", "", "foodname_pumpkin_tart"},
        {"ITFO_RAMSEYCOOK", "meal_ramseycook_checkbonus", "", "mealname_ramseycook"},
        {"ITFO_RASPBERRYDRINK", "meal_raspberrydrink_checkbonus", "nob_checkmeal_raspberrydrink", "mealname_raspberrydrink"},
        {"ITFO_RASPBERRYTINCTURE", "meal_raspberrytincture_checkbonus", "nob_checkmeal_raspberrytincture", "mealname_raspberrytincture"},
        {"ITFO_RASPBERRY_TART", "meal_raspberry_tart_checkbonus", "", "foodname_raspberry_tart"},
        {"ITFO_RATSTICK", "meal_ratstick_checkbonus", "nob_checkmeal_ratstick", "mealname_ratstick"},
        {"ITFO_REDSTEW", "meal_redstew_checkbonus", "", "foodname_redstew"},
        {"ITFO_RIVERMIRTSOUP", "meal_rivermirtsoup_checkbonus", "nob_checkmeal_rivermirtsoup", "mealname_rivermirtsoup"},
        {"ITFO_ROASTEDINSECTS", "meal_roastedinsects_checkbonus", "nob_checkmeal_roastedinsects", "mealname_roastedinsects"},
        {"ITFO_SCAVENGERSHASHLIK", "meal_scavengershashlik_checkbonus", "nob_checkmeal_scavengershashlik", "mealname_scavengershashlik"},
        {"ITFO_SHEPARDROAST", "meal_shepardroast_checkbonus", "nob_checkmeal_shepardroast", "mealname_shepardroast"},
        {"ITFO_SIMPLEOYSTERS", "meal_simpleoysters_checkbonus", "nob_checkmeal_simpleoysters", "mealname_simpleoysters"},
        {"ITFO_SLAGERMEAT", "meal_slagermeat_checkbonus", "", "foodname_slagermeat"},
        {"ITFO_SMOKEDHERBFISH", "meal_smokedherbfish_checkbonus", "nob_checkmeal_smokedherbfish", "mealname_smokedherbfish"},
        {"ITFO_SOUTHERNFRUIT_TART", "meal_southernfruit_tart_checkbonus", "", "foodname_southernfruit_tart"},
        {"ITFO_SPEEDHERBOYSTERS", "meal_speedherboysters_checkbonus", "nob_checkmeal_speedherboysters", "mealname_speedherboysters"},
        {"ITFO_SPEEDSTEW", "meal_speedstew_checkbonus", "nob_checkmeal_speedstew", "mealname_speedstew"},
        {"ITFO_SPICYFISH", "meal_spicyfish_checkbonus", "nob_checkmeal_spicyfish", "mealname_spicyfish"},
        {"ITFO_SPICYFISHSOUP", "meal_spicyfishsoup_checkbonus", "", "mealname_spicyfishsoup"},
        {"ITFO_SPICYPIE", "meal_spicypie_checkbonus", "nob_checkmeal_spicypie", "mealname_spicypie"},
        {"ITFO_SQ114_BEVINHONEY", "meal_sq114_bevinhoney_checkbonus", "", "foodname_sq114_bevinhoney"},
        {"ITFO_SQ224_ERGOHONEY", "meal_sq224_ergohoney_checkbonus", "", "foodname_sq224_ergohoney"},
        {"ITFO_STRENGTHJAM", "meal_strengthjam_checkbonus", "", "mealname_strengthjam"},
        {"ITFO_SWEETBUN", "meal_sweetbun_checkbonus", "nob_checkmeal_sweetbun", "mealname_sweetbun"},
        {"ITFO_TROLLNIGHTSHADE_TART", "meal_trollnightshade_tart_checkbonus", "", "foodname_trollnightshade_tart"},
        {"ITFO_TROLLSOUP", "meal_trollsoup_checkbonus", "", "mealname_trollsoup"},
        {"ITFO_VEGEPIE", "meal_vegepie_checkbonus", "nob_checkmeal_vegepie", "mealname_vegepie"},
        {"ITFO_WEEDSTEW", "meal_weedstew_checkbonus", "nob_checkmeal_weedstew", "mealname_weedstew"},
        {"ITFO_WILDSTRAWBERRY_TART", "meal_wildstrawberry_tart_checkbonus", "", "foodname_wildstrawberry_tart"},
        {"ITFO_WILDTROLLSTEW", "meal_wildtrollstew_checkbonus", "", "foodname_wildtrollstew"},
        {"ITFO_WOLFSDENRATIONS", "meal_wolfsdenration_checkbonus", "", "mealname_wolfsdenrations"},
    };

    struct DishAlias
    {
        const char* item;
        const char* canonicalItem;
    };

    // Jil accepts the canonical instance only, never these alternate items.
    inline constexpr DishAlias dishAliases[] =
    {
        {"ITCI_RIVERMIRTSOUP", "ITFO_RIVERMIRTSOUP"},
        {"ITCI_SPEEDHERBOYSTERS", "ITFO_SPEEDHERBOYSTERS"},
        {"ITCI_TRAP112_FATSTEW", "ITFO_FATSTEW"},
        {"ITCI_TRAP112_HUNTERSPECIAL", "ITFO_HUNTERSPECIAL"},
        {"ITCI_TRAP112_MEATPACKS", "ITFO_MEATPACKS"},
        {"ITCI_TRAP112_SIMPLEOYSTERS", "ITFO_SIMPLEOYSTERS"},
        {"ITCI_TRAP112_SMOKEDHERBFISH", "ITFO_SMOKEDHERBFISH"},
        {"ITCI_TRAP112_SPEEDSTEW", "ITFO_SPEEDSTEW"},
        {"ITCI_ZANZIBART_APPLE_TART", "ITFO_APPLE_TART"},
        {"ITCI_ZANZIBART_BANANA_TART_01", "ITFO_BANANA_TART"},
        {"ITCI_ZANZIBART_BANANA_TART_02", "ITFO_BANANA_TART"},
        {"ITCI_ZANZIBART_CARROT_TART_01", "ITFO_CARROT_TART"},
        {"ITCI_ZANZIBART_CARROT_TART_02", "ITFO_CARROT_TART"},
        {"ITCI_ZANZIBART_FLAMETHORN_TART_01", "ITFO_FLAMETHORN_TART"},
        {"ITCI_ZANZIBART_FLAMETHORN_TART_02", "ITFO_FLAMETHORN_TART"},
        {"ITCI_ZANZIBART_GRAPE_TART_01", "ITFO_GRAPE_TART"},
        {"ITCI_ZANZIBART_GRAPE_TART_02", "ITFO_GRAPE_TART"},
        {"ITFO_DEXDUMPLINGS_WEAK", "ITFO_DEXDUMPLINGS"},
        {"ITFO_FISHFILLETPERM_WEAK", "ITFO_FISHFILLETPERM"},
        {"ITFO_MARTHSOUP4_WEAK", "ITFO_MARTHSOUP4"},
        {"ITFO_STRENGTHJAM_WEAK", "ITFO_STRENGTHJAM"},
    };

    struct BonusFood
    {
        const char* item;
        const char* name;
        const char* bonus;
        bool onlyOnce;
        int required;
        int hardcoreRequired;
    };

    inline constexpr BonusFood bonusFoods[] =
    {
        {"ITAT_CRAWLERMANDIBLES", "throphyname_crawlermandibles", "mandibles_bonus", true, 11, 11},
        {"ITAT_STING", "throphyname_sting", "bloodfly_bonus", true, 11, 11},
        {"ITFO_APPLE", "foodname_apple", "apple_bonus", false, 25, 50},
        {"ITFO_BERRY_HERB", "foodname_berry_herb", "forestberry_bonus", false, 25, 50},
        {"ITPL_MUSHROOM_01", "plantname_mushroom_01", "dunkelpilz_bonus", false, 50, 75},
    };

    inline constexpr const char* mealBonusCounter = "meal_pointsbonus";
    inline constexpr int mealBonusRequired = 5;
    inline constexpr const char* hardcoreFoodBonus = "hardcore_foodbonus";
    // Jil offers 55 dishes but stops after 54 deliveries.
    inline constexpr int jilDeliveryLimit = 54;
}
