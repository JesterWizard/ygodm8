OUTPUT_ARCH(arm)

UNK2C5 = 0x2C5;
UNK12 = 0x12;

SECTIONS
{
    /* bss*/
    gPaletteBuffer = 0x02000000;
    gBgVram = 0x02000400;
    gVr = 0x02000400;
    gVramBuffer = 0x02000400;
    gOamBuffer = 0x02018400;
    gSharedMem = 0x02018800;
    /*^these are possibly defined in share.c, because the next symbol is g201CB20, which is in that file*/

    g201CB20 = 0x201CB20;
    g201CB24 = 0x201CB24;
    g201CB28 = 0x201CB28;
    g201CB2C = 0x201CB2C;


    g201CB30 = 0x0201CB30;
    g201CB34 = 0x0201CB34;

    . = 0x0201CB38;
    .bss : {
      src/card.o(.bss);
      src/duel/ai.o(.bss);
      src/monster_attack_screen.o(.bss);
      src/deck_menu.o(.bss);
    }

    /*
    gUnk201CB38 = 0x0201CB38;
    gUnk201CB39 = 0x0201CB39;

    g201CB3C = 0x201CB3C;
    g201CB40 = 0x201CB40;
    g201CB44 = 0x201CB44;

    g201CB50 = 0x201CB50;
    */


    g201CB58 = 0x201CB58;
    g201CB59 = 0x201CB59;
    g201CB60 = 0x201CB60;
    g201EE60 = 0x0201EE60;
    g201EE61 = 0x0201EE61;
    g201EE68 = 0x201EE68;
    gCardNameWorkingBuffer = 0x201EE70;
    gCardNameRenderBuffer = 0x201EEE0;

    . = 0x02020A00;
    .ewram : {
      *libgcc.a:*o(.bss);
    }

    g2020C00 = 0x2020C00;

    g2020DC8 = 0x02020DC8;
    g2020DCC = 0x02020DCC;
    g2020DD0 = 0x02020DD0;

    gPlayerName = 0x02020DE0;


    gRepeatedOrNewButtons = 0x02020DF4;
    gPressedButtons = 0x02020DF8; /* TODO: rename to gButtons */
    gNewButtons = 0x02020DFC;
    g2020E00 = 0x2020E00;
    gRepeatedButtonsCounter = 0x2020E04;

    gTrunkMenu = 0x02020E10;
    gTotalCardQty = 0x02021460;
    gTrunkCardQty = 0x02021790;
    gUnk2021AB4 = 0x02021AB4;


    gStatMod = 0x02021AC0;
    gCardInfo = 0x02021AD0;
    gShopSelectedCard = 0x2021AF0;
    gAnte = 0x02021B04;

    g2021B10 = 0x2021B10;
    g2021B50 = 0x2021B50;
    g2021B90 = 0x2021B90;
    gDigitBufferU64 = 0x2021BE0;
    g2021BF8 = 0x02021BF8;
    sAI_Command = 0x02021C00;
    gHideEffectText = 0x02021C08;
    gCardEffectTextData = 0x02021C10;
    gDeckCapacity = 0x02021C1C;
    gDuelistLevel = 0x02021C20;
    gDeckMenu = 0x02021C30;
    g2021C8C = 0x02021C8C;
    g2021C90 = 0x2021C90;
    gLanguage = 0x02021CF8;
    gUnk2021D00 = 0x02021D00;
    gUnk2021D04 = 0x02021D04;
    gDuelData = 0x02021D10;

    g2021D6C = 0x2021D6C;

    g2021D70 = 0x02021D70;
    g2021D80 = 0x02021D80;
    g2021D98 = 0x02021D98;
    g2021D9C = 0x02021D9C;


    gLinkDuelMenuData = 0x02021DA0;

    sGameMenuData = 0x02021DB0;

    gDuelistStatus = 0x02021DB8;

    gCardPasswordDigits = 0x02021DC0;

    /*menu_input (menu_button_input?)*/
    gInputRepeatTimer = 0x02021DC8;
    gFilteredInput = 0x02021DCC;




    gMoney = 0x2021DD0;

    /*???*/
    g2021DD8 = 0x2021DD8;

    /*permanent_effect but also used in turn_effect (might be one file)*/
    gActiveEffect = 0x2021DE0;

    /*card_shop*/
    gShopCardQty = 0x2021DF0;
    gShopTempCardQty = 0x2022120;
    sCardShop = 0x2022450;
    gPlayerTempCardQty = 0x2022B80;


    g2022EA8 = 0x02022EA8;

    /*card_sort*/
    gCardSortContext = 0x02022EB0;

    /*trade_menu*/
    g2022EC0 = 0x02022EC0;
    g20231E1 = 0x20231E1;
    g2023E68 = 0x2023E68;
    g2023E69 = 0x2023E69;
    g2023E79 = 0x2023E79;
    g2023E71 = 0x2023E71;
    g2023E7B = 0x2023E7B;


    sActionData = 0x02023E80;
    gUnk2023EA0 = 0x02023EA0;
    gDuel = 0x02023EC0;
    gTurnDuelistBattleState = 0x02023FC0;
    gTurnZones = 0x02023FD0;
    gFixedZones = 0x2024040;
    gTurnHands = 0x20240B0;
    gSelectedCard = 0x20240D8;
    gIsPlayerTurnOver = 0x20240E0;
    g20240E4 = 0x20240E4;
    gDuelDecks = 0x20240F0;
    g2024144 = 0x2024144;
    gDuelType = 0x020241FC;
    gDuelCursor = 0x020241F0;

    gNumTributes = 0x02024200;

    gBG3HOFS = 0x2024204;
    gBG2VOFS = 0x202420C;
    gBG0HOFS = 0x2024214;
    gBG3VOFS = 0x2024218;
    gBLDCNT = 0x2024228;
    gBLDALPHA = 0x2024238;
    gBLDY = 0x2024230;
    gBG1VOFS = 0x202422C;
    gBG0VOFS = 0x2024240;
    gBG1HOFS = 0x2024248;
    gBG2HOFS = 0x202424C;
    gBG2PA = 0x2024234;
    gBG2PB = 0x2024220;
    gBG2PC = 0x2024208;
    gBG2PD = 0x2024224;
    gBG2X_L = 0x202423C;
    gBG2X_H = 0x2024210;
    gBG2Y_L = 0x2024244;
    gBG2Y_H = 0x202421C;

    gMonEffect = 0x02024250;
    gLifePointsOutsideDuel = 0x02024254;

    gDuelLifePoints = 0x02024258;

    gSpellEffectData = 0x02024260;

    gOverworld = 0x02024270;

    g20244BC = 0x20244BC;

    gFlags = 0x20244D0;

    sPasswordData = 0x2024510;
    g2024520 = 0x2024520;
    g2024588 = 0x2024588;
    g202458C = 0x202458C;
    g2024590 = 0x2024590;

    /* rng */
    gLfsrState = 0x2024594;
    gLfsrStateBackup = 0x2024598;


    gTrapEffectData = 0x020245A0;
    gWhoseTurn = 0x020245A8;
    g20245AC = 0x20245AC;
    g8D2CF0 = 0x080D2CF0;
    gDigitBufferU16 = 0x2021BD0;
    g2025840 = 0x2025840;

    /* IntrMain IWRAM copy (0x800 bytes). Vanilla address; HQ mixer runs from MixerBuffer instead. */
    g3000000 = 0x03000000;
    g3000400 = 0x03000400;
    g3000C00 = 0x3000C00;
    g3000C38 = 0x03000C38;
    g3000C6C = 0x03000C6C;
    g3000C78 = 0x03000C78;
    g3001078 = 0x03001078;
    g80C1A68 = 0x080C1A68;
    g80C1BC8 = 0x080C1BC8;
    gXcmdTable = 0x08AEA904;

    . = 0x08000000;
    .text :
    {
        asm/crt0.o(.text);

        src/cutscene.o(.text);
        src/cutscene.o(.text_8004260);
        asm/cutscenes.o(.text);
        src/cutscene.o(.text_8004318);
        src/cutscene.o(.text_80043D0);
        asm/cutscenes.o(.text_after_8004318);
        src/cutscene.o(.text_80045D4);
        src/cutscene.o(.text_8004678);
        src/cutscene.o(.text_8004730);
        asm/cutscenes.o(.text_after_80045D4);
        src/cutscene.o(.text_8004894);
        src/cutscene.o(.text_80048F8);
        asm/cutscenes.o(.text_after_8004894);
        src/cutscene.o(.text_8004A18);
        src/cutscene.o(.text_8004B44);
        src/cutscene.o(.text_8004C30);
        src/cutscene.o(.text_8004CFC);
        asm/cutscenes.o(.text_after_8004C30);
        src/cutscene.o(.text_8004D34);
        asm/cutscenes.o(.text_after_8004D34);
        src/cutscene.o(.text2);
        src/world_map.o(.text);
        asm/world_map.o(.text);
        src/world_map.o(.text_80054C4);
        asm/world_map.o(.text_after_80054C4);
        src/world_map.o(.text_8005590);
        asm/world_map.o(.text_after_8005590);
        src/world_map.o(.text_80055D8);
        asm/world_map.o(.text_after_80055D8);
        src/world_map.o(.text_80056AC);
        src/world_map.o(.text_80056CC);
        asm/world_map.o(.text_after_80056CC);
        src/world_map.o(.text_80056F8);
        src/start_menu.o(.text);
        src/naming_screen.o(.text);
        asm/naming_screen.o(.text);
        src/naming_screen.o(.text_8006B40);
        asm/naming_screen.o(.text_after_8006B40);
        src/naming_screen.o(.text_80072A8);
        src/naming_screen.o(.text_8007350);
        asm/naming_screen.o(.text_after_80072A8);
        src/naming_screen.o(.text_80074CC);
        asm/naming_screen.o(.text_after_80074CC);
        src/naming_screen.o(.text_80075B0);
        asm/status_menu.o(.text);
        src/status_menu.o(.text_80079C4);
        asm/status_menu.o(.text_after_80079C4);
        src/status_menu.o(.text_8007AB8);
        asm/status_menu.o(.text_after_8007AB8);
        src/status_menu.o(.text_8007BB0);
        asm/status_menu.o(.text_after_8007BB0);
        src/status_menu.o(.text_8007DE4);
        src/status_menu.o(.text_8007EA8);
        asm/status_menu.o(.text_after_8007DE4);

        /* SDK\src\samples\functional_sample\share.c */
        src/code_8008030.o(.text);


        src/trunk.o(.text);
        asm/code_8009228.o(.text);
        src/code_8009E3C.o(.text_8009F58);
        src/code_8009E3C.o(.text_800A054);
        src/code_8009E3C.o(.text_800A260);
        asm/code_8009228.o(.text_after_8009F58);
        src/code_8009E3C.o(.text);
        asm/code_8009228.o(.text2);
        src/code_800AC64.o(.text);

        src/code_800AC64.o(.text_800B0AC);
        asm/code_8009228.o(.text_after_800B0AC);
        asm/code_8009228.o(.text3);
        src/code_800AC64.o(.text_800B0C8);
        src/code_800AC64.o(.text_800B0E4);
        asm/code_8009228.o(.text_after_800B0C8);
        src/code_800AC64.o(.text_800B10C);
        src/code_800AC64.o(.text_800B134);
        asm/code_8009228.o(.text_after_800B134);
        src/code_800AC64.o(.text_800B158);
        src/code_800AC64.o(.text_800B17C);
        src/code_800AC64.o(.text_800B194);
        asm/code_8009228.o(.text_after_800B17C);
        src/code_800AC64.o(.text_800B1E4);

        src/card.o(.text); /*second part is duel_trunk_menu?*/

        asm/code1.o(.text);
        src/duel_trunk_menu.o(.text_800D484);
        asm/code1.o(.text_after_800D484);
        src/duel_trunk_menu.o(.text_800D580);
        asm/code1.o(.text_after_800D580);
        src/duel_trunk_menu.o(.text_800D78C);
        src/duel_trunk_menu.o(.text);
        asm/code1.o(.text2);
        src/duel_trunk_menu.o(.text_800DCAC);
        src/duel_trunk_menu.o(.text_800DD08);
        src/duel_trunk_menu.o(.text_800DD1C);
        asm/code1.o(.text_after_800DD08);

        src/digit.o(.text);
        src/compression.o(.text);
        src/duel/ai.o(.text);
        src/monster_attack_screen.o(.text);
        src/effect_text.o(.text);

        src/deck_menu.o(.text);
        asm/code2.o(.text);
        src/deck_menu.o(.text_801E9EC);
        asm/code2.o(.text_after_801E9EC);
        src/code_801EF30.o(.text);
        src/code_22.o(.text);

        src/main.o(.text);
        src/duel/exodia.o(.text);
        src/text.o(.text);
        src/duel/duel_main.o(.text);
        asm/code3.o(.text);
        src/duel/duel_main.o(.textsub8023720);
        asm/code3.o(.text_after_8023720);
        src/duel/duel_main.o(.textsub80238C4);
        asm/code3.o(.text_after_80238C4);
        src/duel/duel_main.o(.textsub8023998);
        src/duel/duel_main.o(.textsub8023A14);
        src/duel/duel_main.o(.textsub8023A44);
        asm/code3.o(.text_after_8023A44);
        src/duel/duel_main.o(.textsub8023A98);
        src/duel/duel_main.o(.textsub8023AE4);
        asm/code3.o(.text_after_8023AE4);
        src/duel/duel_main.o(.textsub8023B30);
        asm/code3.o(.text_after_8023B30);
        src/duel/duel_main.o(.textsub8023B7C);
        asm/code3.o(.text_after_8023B7C);
        src/duel/duel_main.o(.textsub8023BC8);
        src/duel/duel_main.o(.textsub8023C14);
        src/duel/duel_main.o(.textsub8023C58);
        src/duel/duel_main.o(.textsub8023CC0);
        asm/code3.o(.text_after_8023C14);
        src/duel/duel_main.o(.textsub8023D20);
        asm/code3.o(.text_after_8023D7C);
        src/duel/duel_main.o(.textsub8023D7C);
        src/duel/duel_main.o(.textsub8023DD8);
        src/duel/duel_main.o(.textsub8023E28);
        asm/code3.o(.text_after_8023DD8);
        src/duel/duel_main.o(.textsub8023EB8);
        src/duel/duel_main.o(.textsub8023EDC);
        src/duel/duel_main.o(.textsub8023EF8);
        src/duel/duel_main.o(.textsub8023F4C);
        src/duel/duel_main.o(.textsub8023F90);
        asm/code3.o(.text_after_8023EDC);
        src/duel/duel_main.o(.textsub8023FD4);
        asm/code3.o(.text_after_8023FD4);
        src/duel/duel_main.o(.textsub8024018);
        asm/code3.o(.text_after_8024018);
        src/duel/duel_main.o(.textsub802405C);
        asm/code3.o(.text_after_802405C);
        src/duel/duel_main.o(.textsub802408C);
        src/duel/duel_main.o(.textsub80240BC);
        src/duel/duel_main.o(.textsub80240CC);
        src/duel/duel_main.o(.textsub802417C);
        asm/code3.o(.text_after_80240BC);
        src/duel/duel_main.o(.textsub802421C);
        asm/code3.o(.text_after_802421C);
        src/code_8023544.o(.text);
        src/code_8024328.o(.text);
        asm/code3.o(.text2);
        src/code_8024328.o(.text2sub8024384);
        asm/code3.o(.text2_after_8024384);
        src/code_8024328.o(.text_80243CC);
        asm/code3.o(.text2_after_80243CC);
        src/code_8024328.o(.text2_8024414);
        src/code_8024328.o(.text2_802445C);
        asm/code3.o(.text2_after_8024414);
        src/code_8024328.o(.text2_80244B8);
        asm/code3.o(.text2_after_80244B8);
        src/code_8024328.o(.text2sub8024500);
        src/code_8024328.o(.text2sub8024548);
        asm/code3.o(.text2_after_8024500);
        src/code_8024328.o(.text2sub8024568);
        src/main_menu.o(.text);
        asm/main_menu.o(.text);
        src/main_menu.o(.text_8024ECC);
        src/main_menu.o(.text_8024F40);
        src/main_menu.o(.text_8024F6C);
        asm/main_menu.o(.text_after_8024F40);
        src/main_menu.o(.text_8024FB8);
        asm/main_menu.o(.text_after_8024FB8);
        src/main_menu.o(.text_8025000);
        asm/main_menu.o(.text_after_8025000);
        src/main_menu.o(.text_8025048);
        asm/main_menu.o(.text_after_8025048);
        src/main_menu.o(.text_8025108);
        asm/main_menu.o(.text_after_8025108);
        src/main_menu.o(.text_8025170);
        asm/main_menu.o(.text_after_8025170);
        src/main_menu.o(.text_80251D8);
        asm/main_menu.o(.text_after_80251D8);
        src/main_menu.o(.text_8025228);
        asm/main_menu.o(.text_after_8025228);
        src/main_menu.o(.text_80252B8);
        src/main_menu.o(.text_80252DC);
        src/main_menu.o(.text_8025340);
        asm/main_menu.o(.text_after_80252B8);
        src/main_menu.o(.text_80253A4);
        asm/main_menu.o(.text_after_80253A4);
        src/main_menu.o(.text_80253E8);
        asm/main_menu.o(.text_after_80253E8);
        src/main_menu.o(.text_8025424);
        asm/main_menu.o(.text_after_8025424);
        src/main_menu.o(.text_8025460);
        asm/main_menu.o(.text_after_8025460);
        src/duel/duel_status.o(.text);
        src/ante.o(.text);
        src/password_terminal.o(.text);
        src/god_cards.o(.text);


        /*menu_input*/
        src/code_802612C.o(.text);


        src/duel/return_monster.o(.text);
        src/print_card.o(.text);
        src/copyright_screens.o(.text);


        src/money.o(.text);


        /*combine these 3 files?*/
        src/duel/permanent_effect.o(.text);
        src/duel/permanent_effect.o(.text3_802AAF0);
        asm/code3.o(.text3);
        src/duel/permanent_effect.o(.text3_802ACC0);
        src/duel/turn_effect.o(.text3_802ADA4);
        src/duel/permanent_effect.o(.text3_802ADCC);
        src/duel/turn_effect.o(.text3_802ADF4);
        src/duel/turn_effect.o(.text3_802AE44);
        src/duel/turn_effect.o(.text);



        src/card_shop.o(.text);

        src/code_8030B14.o(.text);
        asm/code3.o(.text4);
        src/code_8030B14.o(.text4_8030D54);
        asm/code3.o(.text4_after_8030D54);
        src/code_8030B14.o(.text4_8030D84);
        src/code_8030B14.o(.text4_8030DB0);
        asm/code3.o(.text4_after_8030D84);
        src/code_8030B14.o(.text4sub8030DDC);
        src/code_8030B14.o(.text4_8030E10);
        src/code_8030B14.o(.text4_8030E30);
        asm/code3.o(.text4_after_8030DDC);
        src/code_8030B14.o(.text4_8030E5C);
        src/code_8030B14.o(.text4_8030E88);
        asm/code3.o(.text4_after_8030E88);
        src/code_8030B14.o(.text4_8030EBC);
        asm/code3.o(.text4_after_8030EBC);
        src/code_8030B14.o(.text4_8030ECC);
        asm/code3.o(.text4_after_8030ECC);
        src/code_8030B14.o(.text4_8030EE0);
        asm/code3.o(.text4_after_8030EE0);
        src/code_8030B14.o(.text4_8030EF0);
        asm/code3.o(.text4_after_8030EF0);
        src/code_8030B14.o(.text4_8030F90);
        src/code_8030B14.o(.text4_8031090);
        asm/code3.o(.text4_after_8030F90);
        src/code_8030B14.o(.text4_8030EF0);
        asm/code3.o(.text4_after_8030EF0);
        src/code_8030B14.o(.text4_8030F90);
        asm/code3.o(.text4_after_8030F90);
        src/code_8030B14.o(.text4_8031130);
        src/code_8030B14.o(.text4_80311CC);
        asm/code3.o(.text4_after_80311CC);
        src/code_8030B14.o(.text4_8031278);
        asm/code3.o(.text4_after_8031278);
        src/code_8030B14.o(.text4_8031354);
        src/code_8030B14.o(.text4_8031424);
        asm/code3.o(.text4_after_8031354);
        src/code_8030B14.o(.text4_80314E8);
        asm/code3.o(.text4_after_80314E8);
        src/code_8030B14.o(.text4_80315A0);
        asm/code3.o(.text4_after_80315A0);
        src/code_8030B14.o(.text4_8031664);
        asm/code3.o(.text4_after_8031664);
        src/code_8030B14.o(.text4_803171C);
        asm/code3.o(.text4_after_803171C);
        src/code_8030B14.o(.text4_80317D4);
        asm/code3.o(.text4_after_80317D4);
        src/code_8030B14.o(.text4_8031FC4);
        asm/code3.o(.text4_after_8031FC4);
        src/code_8030B14.o(.text4_803204C);
        asm/code3.o(.text4_after_803204C);
        src/code_8030B14.o(.text4_80320C8);
        asm/code3.o(.text4_after_80320C8);
        src/code_8030B14.o(.text4_8032148);
        src/code_8030B14.o(.text4_80321CC);
        src/code_8030B14.o(.text4_803229C);
        asm/code3.o(.text4_after_803229C);
        src/code_8030B14.o(.text4);
        asm/code3.o(.text4b);
        src/code_8030B14.o(.text4_80325D4);
        src/code_8030B14.o(.text4_8032644);
        src/code_8030B14.o(.text4_8032660);
        src/code_8030B14.o(.text4_803268C);
        asm/code3.o(.text4_after_8032644);
        src/code_8030B14.o(.text4_803269C);
        asm/code3.o(.text4_after_803269C);
        src/code_8030B14.o(.text4sub80326B8);
        src/code_8030B14.o(.text4_80326D4);
        src/code_8030B14.o(.text4_80326EC);
        asm/code3.o(.text4_after_80326B8);
        src/code_8030B14.o(.text4_8032714);
        src/code_8030B14.o(.text4_after_8032714);
        src/code_8030B14.o(.text4_80327A8);
        asm/code3.o(.text4_after_80327A8);
        src/code_8030B14.o(.text4_80327B8);
        src/code_8030B14.o(.text4_after_80327B8);
        src/code_8030B14.o(.text4_80327FC);
        src/code_8030B14.o(.text4_803281C);
        src/code_8030B14.o(.text4_8032830);
        asm/code3.o(.text4_after_803281C);

        src/card_sort.o(.text);
        src/card_sort.o(.text5_8032E98);
        asm/code3.o(.text5);
        src/card_sort.o(.text5_8032F50);
        asm/code3.o(.text5_after_8032F50);
        src/card_sort.o(.text5_8033008);
        asm/code3.o(.text5_after_8033008);
        src/card_sort.o(.text5_80330C0);
        asm/code3.o(.text5_after_80330C0);
        src/card_sort.o(.text5_8033158);
        src/card_sort.o(.text5_8033210);
        asm/code3.o(.text5_after_8033210);
        src/card_sort.o(.text5_80332C8);
        src/card_sort.o(.text5_8033380);
        asm/code3.o(.text5_after_8033380);
        src/card_sort.o(.text5_8033438);
        src/card_sort.o(.text5_80334D0);
        asm/code3.o(.text5_after_80334D0);
        src/card_sort.o(.text5_8033588);
        asm/code3.o(.text5_after_8033588);
        src/card_sort.o(.text5_8033634);
        asm/code3.o(.text5_after_8033634);
        asm/code3.o(.text5_after_8033158);
        asm/code3.o(.text5_after_80332C8);
        src/card_sort.o(.text5_80336E0);
        asm/code3.o(.text5_after_80336E0);
        src/card_sort.o(.text5_803378C);
        src/card_sort.o(.text5_8033818);
        asm/code3.o(.text5_after_8033818);
        src/card_sort.o(.text5_80338C4);
        asm/code3.o(.text5_after_80338C4);
        src/card_sort.o(.text5_8033978);
        asm/code3.o(.text5_after_8033978);
        src/card_sort.o(.text5_8033A2C);
        src/card_sort.o(.text5_8033AE0);
        asm/code3.o(.text5_after_8033AE0);
        src/card_sort.o(.text5_8033B74);
        asm/code3.o(.text5_after_8033B74);
        src/card_sort.o(.text5_8033C28);
        src/card_sort.o(.text5_8033CB4);
        asm/code3.o(.text5_after_8033CB4);
        src/card_sort.o(.text5_8033D60);
        asm/code3.o(.text5_after_8033D60);
        src/card_sort.o(.text5_8033E0C);
        asm/code3.o(.text5_after_8033E0C);
        src/card_sort.o(.text5_8033EB8);
        src/card_sort.o(.text5_8033F44);
        src/card_sort.o(.text5_8033FF0);
        src/card_sort.o(.text5_8034078);
        asm/code3.o(.text5_after_8033FF0);
        src/card_sort.o(.text5_8034120);
        src/card_sort.o(.text5_80341F4);
        asm/code3.o(.text5_after_80341F4);
        src/card_sort.o(.text5_803427C);
        asm/code3.o(.text5_after_803427C);
        src/card_sort.o(.text5_8034324);
        asm/code3.o(.text5_after_8034324);
        src/card_sort.o(.text5_80343CC);
        src/card_sort.o(.text5_8034474);
        src/card_sort.o(.text5_80344FC);
        asm/code3.o(.text5_after_8034474);
        src/card_sort.o(.text5_80345A4);
        src/card_sort.o(.text5_803462C);
        src/card_sort.o(.text5_80346B4);
        asm/code3.o(.text5_after_803462C);
        src/card_sort.o(.text5_8034778);
        asm/code3.o(.text5_after_8034778);
        src/card_sort.o(.text5_803480C);
        src/card_sort.o(.text5_80348D0);
        asm/code3.o(.text5_after_80348D0);
        src/card_sort.o(.text5_8034A8C);
        src/card_sort.o(.text_8034AB8);
        src/card_sort.o(.text5_8034AF0);
        asm/code3.o(.text5_after_8034AB8);
        src/card_sort.o(.text5_8034B44);
        src/card_sort.o(.text5_8034BBC);
        asm/code3.o(.text5_after_8034BBC);
        src/card_sort.o(.text5_8034C00);
        src/card_sort.o(.text5_8034C44);
        asm/code3.o(.text5_after_8034C00);
        src/card_sort.o(.text5_8034C88);
        src/card_sort.o(.text5_8034CCC);
        src/card_sort.o(.text5_8034D18);
        asm/code3.o(.text5_after_8034CCC);
        src/card_sort.o(.text_8034DF8);
        src/card_sort.o(.text_8034E1C);
        src/code_8034E30.o(.text);
        src/title_screen.o(.text);
        src/trade_menu.o(.text);
        src/trade_menu.o(.text6_8038F1C);
        src/trade_menu.o(.text6_80390B8);
        src/trade_menu.o(.text6_803912C);
        asm/code3.o(.text6_after_803912C);
        src/trade_menu.o(.text6_8039308);
        asm/code3.o(.text6_after_8039308);
        src/trade_menu.o(.text6_8039624);
        src/trade_menu.o(.text6_80396B0);
        asm/code3.o(.text6_after_80396B0);
        src/trade_menu.o(.text6_8039724);
        src/trade_menu.o(.text6_8039870);
        src/trade_menu.o(.text6_after_8039870);
        asm/code3.o(.text6_after_8039870);
        src/trade_menu.o(.text6_80399C4);
        asm/code3.o(.text6_after_80399C4);
        src/trade_menu.o(.text6_8039A74);
        src/trade_menu.o(.text6_8039B24);
        src/trade_menu.o(.text6);
        src/trade_menu.o(.text6_8039BDC);
        src/trade_menu.o(.text6_8039C68);
        asm/code3.o(.text6_after_8039C68);
        src/trade_menu.o(.text6c);
        asm/code3.o(.text6_after_8039CE8);
        src/trade_menu.o(.text6_8039D68);
        src/trade_menu.o(.text6_8039D9C);
        src/trade_menu.o(.text6_8039DDC);
        asm/code3.o(.text6_after_8039D9C);
        src/trade_menu.o(.text6_8039E44);
        src/trade_menu.o(.text6_8039E60);
        src/trade_menu.o(.text6_8039EDC);
        asm/code3.o(.text6_after_8039E60);
        src/trade_menu.o(.text6_8039F40);
        asm/code3.o(.text6_after_8039F40);
        src/trade_menu.o(.text6_8039F64);
        src/trade_menu.o(.text6_8039FD8);
        asm/code3.o(.text6_after_8039FD8);
        src/trade_menu.o(.text6_803A04C);
        asm/code3.o(.text6_after_803A04C);
        src/trade_menu.o(.text6a);
        src/trade_menu.o(.text6_803A10C);
        asm/code3.o(.text6_after_803A0AC);
        src/trade_menu.o(.text6_803A17C);
        src/trade_menu.o(.text6_803A1EC);
        asm/code3.o(.text6_after_803A1EC);
        src/trade_menu.o(.text6_803A264);
        src/trade_menu.o(.text6_803A2D4);
        asm/code3.o(.text6_after_803A264);
        src/trade_menu.o(.text6_803A34C);
        src/trade_menu.o(.text6_803A378);
        asm/code3.o(.text6_after_803A34C);
        src/trade_menu.o(.text6_803A3D4);
        src/trade_menu.o(.text6_803A424);
        asm/code3.o(.text6_after_803A424);
        asm/code3.o(.text6_after_803A3D4);
        src/trade_menu.o(.text6_803A448);
        asm/code3.o(.text6_after_803A448);
        src/trade_menu.o(.text6_803A46C);
        asm/code3.o(.text6_after_803A46C);
        src/trade_menu.o(.text6_803A490);
        asm/code3.o(.text6_after_803A490);
        src/trade_menu.o(.text6_803A4B4);
        asm/code3.o(.text6_after_803A4B4);
        src/trade_menu.o(.text6_803A4D8);
        asm/code3.o(.text6_after_803A4D8);
        src/trade_menu.o(.text6_803A4FC);
        asm/code3.o(.text6_after_803A4FC);
        src/trade_menu.o(.text6_803A568);
        asm/code3.o(.text6_after_803A568);
        src/trade_menu.o(.text6_803A588);
        asm/code3.o(.text6_after_803A588);
        src/trade_menu.o(.text6_803A5A8);
        asm/code3.o(.text6_after_803A5A8);
        src/trade_menu.o(.text6_803A5C8);
        asm/code3.o(.text6_after_803A5C8);
        src/trade_menu.o(.text6_803A60C);
        src/trade_menu.o(.text6_803A6F8);
        src/trade_menu.o(.text6_803A7B4);
        src/trade_menu.o(.text6_803A878);
        src/trade_menu.o(.text6_803AA14);
        src/trade_menu.o(.text6_803AAB0);
        asm/code3.o(.text6_after_803A6F8);
        src/trade_menu.o(.text6_803AC2C);
        src/trade_menu.o(.text6_803ACC4);
        asm/code3.o(.text6_after_803ACC4);
        src/trade_menu.o(.text6_803AE50);
        asm/code3.o(.text6_after_803AE50);
        src/trade_menu.o(.text6_803B21C);
        asm/code3.o(.text6_after_803B21C);
        src/trade_menu.o(.text6_803B2A8);
        src/trade_menu.o(.text6_803B31C);
        src/trade_menu.o(.text6_803B468);
        src/trade_menu.o(.text6_803B510);
        src/trade_menu.o(.text6_803B5BC);
        asm/code3.o(.text6_after_803B468);
        src/trade_menu.o(.text6_803B66C);
        src/trade_menu.o(.text6_803B71C);
        src/trade_menu.o(.text6_803B780);
        src/trade_menu.o(.text6_803B7EC);
        asm/code3.o(.text6_after_803B7EC);
        src/trade_menu.o(.text6_803B924);
        src/trade_menu.o(.text6_803B964);
        asm/code3.o(.text6_after_803B924);
        src/trade_menu.o(.text6_803B9B8);
        src/trade_menu.o(.text6_803B9D4);
        src/trade_menu.o(.text6_803BA50);
        src/trade_menu.o(.text6_803BAB4);
        asm/code3.o(.text6_after_803BAB4);
        src/trade_menu.o(.text6_803BAD8);
        asm/code3.o(.text6_after_803BAD8);
        src/trade_menu.o(.text6_803BB4C);
        src/trade_menu.o(.text6_803BBA8);
        asm/code3.o(.text6_after_803BB4C);
        src/trade_menu.o(.text6_803BC18);
        src/trade_menu.o(.text6_803BC88);
        src/trade_menu.o(.text6_803BD18);
        src/trade_menu.o(.text6_803BDA8);
        asm/code3.o(.text6_after_803BD18);
        src/trade_menu.o(.text6_803BE04);
        asm/code3.o(.text6_after_803BE04);
        src/trade_menu.o(.text6_803BE54);
        src/trade_menu.o(.text6_803BE78);
        src/trade_menu.o(.text6_803BE9C);
        asm/code3.o(.text6_after_803BE78);
        src/trade_menu.o(.text6_803BEC0);
        asm/code3.o(.text6_after_803BEC0);
        src/trade_menu.o(.text6_803BEE4);
        asm/code3.o(.text6_after_803BEE4);
        src/trade_menu.o(.text6_803BF08);
        asm/code3.o(.text6_after_803BF08);
        src/trade_menu.o(.text6_803BF2C);
        asm/code3.o(.text6_after_803BF2C);
        src/trade_menu.o(.text6_803BF98);
        asm/code3.o(.text6_after_803BF98);
        src/trade_menu.o(.text6_803BFB8);
        asm/code3.o(.text6_after_803BFB8);
        src/trade_menu.o(.text6_803BFD8);
        asm/code3.o(.text6_after_803BFD8);
        src/trade_menu.o(.text6_803BFF8);
        asm/code3.o(.text6_after_803BFF8);
        src/trade_menu.o(.text6_803C03C);
        src/trade_menu.o(.text6_803C128);
        asm/code3.o(.text6_after_803C128);
        src/trade_menu.o(.text6_803C1E4);
        src/trade_menu.o(.text6_803C308);
        asm/code3.o(.text6_after_803C308);
        src/trade_menu.o(.text6_803C4A4);
        src/trade_menu.o(.text6_803C540);
        asm/code3.o(.text6_after_803C540);
        src/trade_menu.o(.text6_803C6BC);
        asm/code3.o(.text6_after_803C6BC);
        src/trade_menu.o(.text6_803C754);
        asm/code3.o(.text6_after_803C754);
        src/trade_menu.o(.text6_803C8E0);
        asm/code3.o(.text6_after_803C8E0);
        src/trade_menu.o(.text6_803CCAC);
        src/trade_menu.o(.text6_after_803CCAC);
        src/trade_menu.o(.text6_803CDAC);
        src/trade_menu.o(.text6_803CEF8);
        src/trade_menu.o(.text6_803CFA0);
        src/trade_menu.o(.text6_803D04C);
        asm/code3.o(.text6_after_803CEF8);
        src/trade_menu.o(.text6_803D0F8);
        src/trade_menu.o(.text6_803D1A4);
        src/trade_menu.o(.text6_803D208);
        asm/code3.o(.text6_after_803D208);
        src/trade_menu.o(.text6_803D274);
        asm/code3.o(.text6_after_803D274);
        src/trade_menu.o(.text6_803D3CC);
        src/trade_menu.o(.text6_803D40C);
        src/trade_menu.o(.text6_803D43C);
        src/trade_menu.o(.text6_803D490);
        asm/code3.o(.text6_after_803D490);
        src/trade_menu.o(.text6_803D4AC);
        src/trade_menu.o(.text6_803D528);
        src/trade_menu.o(.text6_803D594);
        src/trade_menu.o(.text6_803D5B8);
        asm/code3.o(.text6_after_803D594);
        src/trade_menu.o(.text6_803D62C);
        src/trade_menu.o(.text6_803D688);
        asm/code3.o(.text6_after_803D62C);
        src/trade_menu.o(.text6_803D6F8);
        asm/code3.o(.text6_after_803D6F8);
        src/trade_menu.o(.text6_803D7F8);
        asm/code3.o(.text6_after_803D7F8);
        src/trade_menu.o(.text6_803D888);
        src/trade_menu.o(.text6_803D8E4);
        src/trade_menu.o(.text6_803D934);
        asm/code3.o(.text6_after_803D8E4);
        src/trade_menu.o(.text6_803D958);
        asm/code3.o(.text6_after_803D958);
        src/trade_menu.o(.text6_803D97C);
        asm/code3.o(.text6_after_803D97C);
        src/trade_menu.o(.text6_803D9A0);
        asm/code3.o(.text6_after_803D9A0);
        src/trade_menu.o(.text6_803D9C4);
        asm/code3.o(.text6_after_803D9C4);
        src/trade_menu.o(.text6_803D9E8);
        asm/code3.o(.text6_after_803D9E8);
        src/trade_menu.o(.text6_803DA0C);
        asm/code3.o(.text6_after_803DA0C);
        src/trade_menu.o(.text6_803DA78);
        asm/code3.o(.text6_after_803DA78);
        src/trade_menu.o(.text6_803DA98);
        asm/code3.o(.text6_after_803DA98);
        src/trade_menu.o(.text6_803DAD8);
        asm/code3.o(.text6_after_803DAD8);
        src/trade_menu.o(.text6_803DE90);
        asm/code3.o(.text6_after_803DE90);
        src/trade_menu.o(.text6_803DF3C);
        asm/code3.o(.text6_after_803DF3C);
        src/trade_menu.o(.text6_803DFE8);
        asm/code3.o(.text6_after_803DFE8);
        src/trade_menu.o(.text6_803E094);
        src/trade_menu.o(.text6_after_803E094);
        asm/code3.o(.text6_after_803E094);
        src/trade_menu.o(.text6_803E214);
        asm/code3.o(.text6_after_803E214);
        src/trade_menu.o(.text6_803E254);
        asm/code3.o(.text6_after_803E254);
        src/trade_menu.o(.text6_803E35C);
        asm/code3.o(.text6_after_803E35C);
        src/trade_menu.o(.text6_803E3FC);
        src/trade_menu.o(.text6_after_8039C68_803E488);
        src/trade_menu.o(.text6_after_803E488_803E56C);
        src/trade_menu.o(.text6_after_803E488_803E62C);
        src/trade_menu.o(.text6_after_803E488_803E6F8);
        src/trade_menu.o(.text6_after_803E488_803E7CC);
        src/trade_menu.o(.text6_after_803E7CC);
        asm/code3.o(.text6_after_803E7CC);
        src/trade_menu.o(.text6_803E870);
        src/trade_menu.o(.text6_803E880);
        src/trade_menu.o(.text6_803E96C);
        src/trade_menu.o(.text6_803EA34);
        asm/code3.o(.text6_after_803E880);
        src/trade_menu.o(.text6_803EB00);
        asm/code3.o(.text6_after_803EB00);
        src/trade_menu.o(.text6_803EBD4);
        asm/code3.o(.text6_after_803EBD4);
        src/trade_menu.o(.text6_803EC58);
        asm/code3.o(.text6_after_803EC58);
        src/trade_menu.o(.text6_803ECA0);
        asm/code3.o(.text6_after_803ECA0);
        src/trade_menu.o(.text6_803ED04);
        src/trade_menu.o(.text6_803ED68);
        src/code_803ED78.o(.text); /*clear_gfx_ram_buffers.o */

        src/duel/FINAL_effect.o(.text);
        src/duel/code_803F02C.o(.text);
        src/duel/duel_textbox.o(.text);
        src/duel/code_8041C94.o(.text);
        src/duel/code_80421CC.o(.text);
        src/duel/duel_util.o(.text);
        src/duel/code_8043EF4.o(.text);

        src/code_8044E50.o(.text);
        src/code_8044E50.o(.text_8044EC8);
        asm/code_803F02C.o(.text);
        src/code_8044E50.o(.text_804505C);
        asm/code_803F02C.o(.text_after_804505C);
        src/code_8044E50.o(.text_8045080);
        asm/code_803F02C.o(.text_after_8045080);
        src/code_8044E50.o(.text_80450B0);
        asm/code_803F02C.o(.text_after_80450B0);
        src/code_8044E50.o(.text2);
        asm/code_803F02C.o(.text2);
        src/code_8044E50.o(.text2_80451D8);
        src/code_8044E50.o(.text2_8045220);
        src/code_8044E50.o(.text2_8045284);

        src/duel/code_80452A8.o(.text);
        src/tribute.o(.text);
        src/io_buffers.o(.text);
        src/duel/monster_effects.o(.text)
        src/duel/life_points.o(.text)
        src/duel/spell_effects.o(.text)


        
        src/overworld/overworld.o(.text);
        src/overworld/overworld_gfx_effects.o(.text);
        src/overworld/code_8051958.o(.text);
        src/overworld/map_transition.o(.text);
        src/overworld/script.o(.text); /*TODO: rename to script_main?*/
        src/overworld/script_commands1.o(.text);
        src/overworld/script_commands2.o(.text);
        
        src/flag.o(.text); /*TODO: move to overworld dir?*/

        src/spell_effects_util.o(.text); /*equip effects*/
        src/card_passwords.o(.text); /*card_password*/
        src/rng.o(.text);
        src/mini_card.o(.text);
        src/duel/trap_effects.o(.text);
        src/duel/turn.o(.text);

        /*lib code*/

        asm/code_80584B4.o(.text);
        src/code_80584B4.o(.text_8058760);
        asm/code_80584B4.o(.text_after_8058760);
        src/code_80584B4.o(.text_80587A0);
        asm/code_80584B4.o(.text_after_80587A0);
        src/code_80584B4.o(.text);
        asm/code_80584B4.o(.text2);
        src/code_80584B4.o(.text_8058E20);
        asm/code_80584B4.o(.text_after_8058E20);
        src/code_8059520.o(.text_8059520);
        asm/code_80584B4.o(.text_after_8059520);
        src/code_80584B4.o(.text_80595C4);
        asm/code_80584B4.o(.text_after_80595C4);
        src/code_80584B4.o(.text_805977C);
        asm/code_80584B4.o(.text_after_805977C);
        src/code_80584B4.o(.text_805999C);
        asm/code_80584B4.o(.text_after_805999C);
        src/code_80584B4.o(.text_80599B0);
        asm/code_80584B4.o(.text_after_80599B0);
        src/code_80599C4.o(.text_80599C4);
        src/code_80599C4.o(.text_8059ABC);
        asm/code_80584B4.o(.text_after_8059ABC);
        src/code_80599C4.o(.text_8059C4C);
        src/code_80584B4.o(.text_8059CC8);
        src/code_80584B4.o(.text_8059D04);
        asm/code_80584B4.o(.text_after_8059D04);
        src/code_8059EA0.o(.text_8059EA0);
        src/code_8059F68.o(.text_8059F68);
        asm/code_80584B4.o(.text_after_8059EA0);
        asm/code_80584B4.o(.text_after_8059CC8);
        src/code_80584B4.o(.text_805A01C);
        asm/code_80584B4.o(.text_after_805A01C);
        src/code_805A0C4.o(.text_805A0C4);
        src/code_805A114.o(.text_805A114);
        asm/code_80584B4.o(.text_after_805A0C4);
        src/code_805A5F0.o(.text_805A5F0);
        asm/code_80584B4.o(.text_after_805A5F0);
        src/code_805A734.o(.text_805A734);
        asm/code_80584B4.o(.text_after_805A734);
        src/code_805A994.o(.text_805A994);
        asm/code_80584B4.o(.text_after_805A994);
        /* libgcc members in retail order (template lesson: archive extraction
         * order != retail order; sizes are identical, only placement differed). */
        *libgcc.a:_call_via_rX.o(.text);
        *libgcc.a:_divdi3.o(.text);
        *libgcc.a:_divsi3.o(.text);
        *libgcc.a:_dvmd_tls.o(.text);
        *libgcc.a:_fixunsdfsi.o(.text);
        *libgcc.a:_modsi3.o(.text);
        *libgcc.a:_muldi3.o(.text);
        *libgcc.a:_udivdi3.o(.text);
        *libgcc.a:_udivsi3.o(.text);
        *libgcc.a:_umoddi3.o(.text);
        *libgcc.a:_umodsi3.o(.text);
        *libgcc.a:dp-bit.o(.text);
        *libgcc.a:fp-bit.o(.text);
        *libgcc.a:_lshrdi3.o(.text);
        *libgcc.a:_negdi2.o(.text);
        *libc.a:bzero.o(.text);
        *libc.a:memcpy.o(.text);
        *libc.a:strcpy.o(.text);
        *libc.a:strlen.o(.text);
        *libc.a:strncpy.o(.text);
        *libc.a:realloc.o(.text);


        /*.rodata*/

        data/data.o(.rodata);
        src/card.o(.rodata);
        data/data.o(.rodata2);
        src/data/starter_trunk.o(.rodata);

        src/trunk.o(.rodata);
        data/data2.o(.rodata);
        src/data/cards_data.o(.rodata);
        data/data3.o(.rodata);
        src/card.o(.rodata2); /*TODO: move to duel_trunk_menu.c*/

        src/data_8DFF4F8.o(.rodata);
        src/compression.o(.rodata);
        src/duel/ai.o(.rodata);
        data/data3.o(.rodata3);
        src/data/decks.o(.rodata);
        data/data4.o(.rodata);
        src/ante.o(.rodata);
        data/data4.o(.rodata2);
        src/duel/monster_effects.o(.rodata);
        src/duel/spell_effects.o(.rodata);
        data/data4.o(.rodata3);
        src/overworld/entities/entities.o(.rodata);
        data/data4.o(.ow_entities);

        *libgcc.a:*.o(.rodata);



        /*.data*/

        data/data5.o(.data);
        src/trunk.o(.data);
        src/card.o(.data);
        data/data5.o(.card);

        src/duel_trunk_menu.o(.data);
        src/data_8DFF4F8.o(.data);


        src/duel/ai.o(.data);
        data/data5.o(.mon_attack_screen);
        src/effect_text.o(.data);
        src/deck_menu.o(.data);
        data/data5.o(.deck_menu);

        src/duel/code_803F02C.o(.rodata);
        data/data5.o(.data2);
        src/duel/code_803F02C.o(.data);
        src/duel/duel_textbox.o(.data);
        src/duel/code_8041C94.o(.data);
        src/duel/code_80421CC.o(.data);
        src/duel/duel_util.o(.data);
        src/duel/code_8043EF4.o(.data);
        src/tribute.o(.data);

        . = ALIGN(4); src/overworld/overworld.o(.data);
        src/overworld/overworld_gfx_effects.o(.data);
        data/data5.o(.data3);
        src/overworld/code_8051958.o(.data);
        data/data5.o(.data3_2);
        src/card_passwords.o(.rodata);
        data/data5.o(.data4);
        src/duel/turn.o(.rodata); /*TODO: .data?*/
        data/data6.o(.data);
    }


    gUnk8094C37 = 0x8094C37;
    gUnk8094CC3 = 0x8094CC3;
    gUnk8094FE4 = 0x8094FE4;
    gUnk8F985E0 = 0x8F985E0;
    gDuelistLevelTooLowText = 0x8DFB654;
    gUnk8E00B30 = 0x8E00B30;
    gDuelTextStrings = 0x8FA2BAC;
    gMyTurnStrings = 0x8FA2C14;
    gTurnVoices = 0x80C180C;
    g80C1824 = 0x80C1824;
    g80C1852 = 0x80C1852;
    g80C188C = 0x80C188C;
    g80C19D8 = 0x80C19D8;
    g8105114 = 0x8105114;
    g80C1891 = 0x80C1891;
    g80C1857 = 0x80C1857;
    g80C185F = 0x80C185F;
    g80C1868 = 0x80C1868;
    g80C1872 = 0x80C1872;
    g80C187A = 0x80C187A;
    g80C1882 = 0x80C1882;
    g80C18D8 = 0x080C18D8;
    g80C1910 = 0x080C1910;
    g80C1948 = 0x080C1948;
    g80C1B18 = 0x080C1B18;
    g80C1C60 = 0x080C1C60;
    gUnk8DFB8A8 = 0x8DFB8A8;
    gUnk8DFBAE8 = 0x8DFBAE8;
    gUnk8DFBDE8 = 0x8DFBDE8;
    g0809553C = 0x809553C;
    gUnk8097D94 = 0x8097D94;
    g08097C94 = 0x8097C94;
    g809508C = 0x809508C;
    g8DFCF0C = 0x8DFCF0C;
    g8DFDB90 = 0x8DFDB90;
    gNextUpOptionLowLevelAnteWarningPrompt = 0x8DFF4A4;
    gNextDownOptionLowLevelAnteWarningPrompt = 0x8DFF4A6;
    g80ADEFC = 0x80ADEFC;
    g80AE02C = 0x80AE02C;
    g80AE1A8 = 0x80AE1A8;
    g80AE370 = 0x80AE370;
    g8DFF4AC = 0x8DFF4AC;
    g8DFF4AE = 0x8DFF4AE;
    g8DE02D0 = 0x8DE02D0;
    g8DE168C = 0x8DE168C;
    g8DE1B3C = 0x8DE1B3C;
    g80AE544 = 0x80AE544;
    g8DFAB54 = 0x8DFAB54;
    g8DFAFF4 = 0x8DFAFF4;
    g8DFA6B4 = 0x8DFA6B4;
    g80AE800 = 0x80AE800;
    g80AEA74 = 0x80AEA74;
    g80AEA78 = 0x80AEA78;
    gScaleTable = 0x8AEA6EC;
    gFreqTable = 0x8AEA7A0;
    g8AEA86C = 0x8AEA86C;
    g8AEA7D0 = 0x8AEA7D0;
    g8AEA7E8 = 0x8AEA7E8;
    g8AEA884 = 0x8AEA884;
    g8F04040 = 0x8F04040;
    g8E0D9C4 = 0x8E0D9C4;
    gMapTilesets = 0x8E119F4; /*pointers to lz compressed overworld map tileset*/
    gLowLayerTilemaps = 0x8E11AE8; /*pointers to overworld map tilemap*/
    gHighLayerTilemaps = 0x8E11BDC;
    g84C9FBC = 0x84C9FBC;
    g82AD06C = 0x82AD06C;
    g82ADC8C = 0x82ADC8C;
    g84D0CE0 = 0x84D0CE0;
    g84CFCE0 = 0x84CFCE0;
    g84D04E0 = 0x84D04E0;
    g84D0EC0 = 0x84D0EC0;
    g84D69D0 = 0x84D69D0;
    g84D59D0 = 0x84D59D0;
    g84D61D0 = 0x84D61D0;
    gCableCarTilemap = 0x841D91C;
    gUnk_8DFF74C = 0x8DFF74C;
    gLegendarySwordTargets = 0x81060A8;
    gSwordOfDarkDestructionTargets = 0x810610D;
    gDarkEnergyTargets = 0x8106172;
    gAxeOfDespairTargets = 0x81061D7;
    gLaserCannonArmorTargets = 0x810623C;
    gInsectArmorWithLaserCannonTargets = 0x81062A1;
    gElfsLightTargets = 0x8106306;
    gBeastFangsTargets = 0x810636B;
    gSteelShellTargets = 0x81063D0;
    gVileGermsTargets = 0x8106435;
    gBlackPendantTargets = 0x810649A;
    gSilverBowAndArrowTargets = 0x81064FF;
    gHornOfLightTargets = 0x8106564;
    gHornOfTheUnicornTargets = 0x81065C9;
    gDragonTreasureTargets = 0x810662E;
    gElectroWhipTargets = 0x8106693;
    gCyberShieldTargets = 0x81066F8;
    gMysticalMoonTargets = 0x810675D;
    gMalevolentNuzzlerTargets = 0x81067C2;
    gVioletCrystalTargets = 0x8106827;
    gBookOfSecretArtsTargets = 0x810688C;
    gInvigorationTargets = 0x81068F1;
    gMachineConversionFactoryTargets = 0x8106956;
    gRaiseBodyHeatTargets = 0x81069BB;
    gFollowWindTargets = 0x8106A20;
    gPowerOfKaishinTargets = 0x8106A85;
    gMagicalLabyrinthTargets = 0x8106AEA;
    gSalamandraTargets = 0x8106B4F;
    gKunaiWithChainTargets = 0x8106BB4;
    gBrightCastleTargets = 0x8106C19;
    gMegamorphTargets = 0x8106C7E;
    gWingedTrumpeterTargets = 0x8106CE3;
    g7CompletedTargets = 0x8106D48;
    gCyclonLaserTargets = 0x8106DAD;
    g82AD2D0 = 0x82AD2D0;

    g8E1165C = 0x8E1165C;
    g8E11664 = 0x8E11664;
    g8E1167C = 0x8E1167C;
    g8E11684 = 0x8E11684;
    g8E0E4CC = 0x8E0E4CC;
    g8E0E53C = 0x8E0E53C;
    g80C1D00 = 0x80C1D00;
    g80C1D06 = 0x80C1D06;
    g80C1D04 = 0x80C1D04;
    g80C1D09 = 0x80C1D09;
    g80C1D11 = 0x80C1D11;
    g80C1D1A = 0x80C1D1A;
    g80C1D24 = 0x80C1D24;
    g80C1D3E = 0x80C1D3E;
    g80C1D42 = 0x80C1D42;
    g80C1D56 = 0x80C1D56;
    g80C1D58 = 0x80C1D58;
    g80C1D62 = 0x80C1D62;
    g80C1D65 = 0x80C1D65;
    g80C1D68 = 0x80C1D68;
    g80C1D6B = 0x80C1D6B;
    g80C1D6E = 0x80C1D6E;
    g80C1D71 = 0x80C1D71;
    gSorlTurnsRemainingTextIds = 0x80C1D80;
    gCursorSpritesStaticFrames = 0x8E01248;
    gCursorSpritesAnimatedFrames = 0x8E01328;
    sNumRequiredTributes = 0x8E0D9B4;
    gE04810 = 0x8E04810;
    gE06810 = 0x8E06810;
    gE08810 = 0x8E08810;
    gE0A810 = 0x8E0A810;
    gE0A8B0 = 0x8E0A8B0;
    gE01370 = 0x8E01370;
    gE01C50 = 0x8E01C50;
    gE02E10 = 0x8E02E10;
    gE04610 = 0x8E04610;
    g8FC488C = 0x8FC488C;
    g8E0CD10 = 0x8E0CD10;
    gMapData = 0x8E19274;
    g8E0CEE0 = 0x8E0CEE0;
    g8E0CF40 = 0x8E0CF40;
    g8E0CFA0 = 0x8E0CFA0;
    g8E0CFC0 = 0x8E0CFC0;
    g8DF1C2A = 0x8DF1C2A;
    g8DF3C00 = 0x8DF3C00;
    gMapCollisions = 0x8E11DC4;
    gE0E674 = 0x8E0E674;
    gE0E754 = 0x8E0E754;
    g8DFFA48 = 0x8DFFA48;
    g8DFF7F0 = 0x8DFF7F0;
    g8E00330 = 0x8E00330;
    g8E00150 = 0x8E00150;
    gE0CFF4 = 0x8E0CFF4;
    g80DF790 = 0x80DF790;
    g8E0D08C = 0x8E0D08C;
    g80DFDA4 = 0x80DFDA4;
    gDFBA4 = 0x80DFBA4;
    g80F09D0 = 0x80F09D0;
    g80F0F00 = 0x80F0F00;
    g80F3160 = 0x80F3160;
    g80F0A50 = 0x80F0A50;
    gE00534 = 0x8E00534;
    gE00538 = 0x8E00538;
    gE0053F = 0x8E0053F;
    gE00546 = 0x8E00546;
    gAED58 = 0x80AED58;
    gB0AE8 = 0x80B0AE8;
    gB0B18 = 0x80B0B18;
    gE00550 = 0x8E00550;
    g80B0B20 = 0x80B0B20;
    g80B0C20 = 0x80B0C20;
    gE0061C = 0x8E0061C;
    g80B0D20 = 0x80B0D20;
    g80B0D50 = 0x80B0D50;
    g80B0D54 = 0x80B0D54;
    gE0081C = 0x8E0081C;
    g80B4894 = 0x80B4894;
    g80B1E94 = 0x80B1E94;
    g80B3E94 = 0x80B3E94;
    gE008B4 = 0x8E008B4;
    gE00880 = 0x8E00880;
    g80B6954 = 0x80B6954;
    g80B8954 = 0x80B8954;
    g8E00AA0 = 0x8E00AA0;
    g80B68D4 = 0x80B68D4;
    g80B48B4 = 0x80B48B4;
    g80B68B4 = 0x80B68B4;
    g80B0E44 = 0x80B0E44;
    gE00AA4 = 0x8E00AA4;
    g89DC020 = 0x89DC020;
    g89DC14C = 0x89DC14C;
    g8F9E35C = 0x8F9E35C;
    g89DC23C = 0x89DC23C;
    g8FA0964 = 0x8FA0964;
    g89DC2DC = 0x89DC2DC;
    gE00AD4 = 0x8E00AD4;
    gE00AD6 = 0x8E00AD6;
    gE00AD8 = 0x8E00AD8;
    gE00ADB = 0x8E00ADB;
    gDeckCapacityUpperLimitForDuelistLevel = 0x80B8974;
    g80B9144 = 0x80B9144;
    gE00AE0 = 0x8E00AE0;
    gStarterDeck = 0x80F3180;
    g80B9194 = 0x80B9194;
    g80B92D8 = 0x80B92D8;
    g8E0CDF0 = 0x8E0CDF0;
    g8E0CE00 = 0x8E0CE00;
    gSortableEntries = 0x8E0CC20; /* ROM word holding pointer to 0x02018800 work buffer */
    g80D0444 = 0x80D0444;
    g8E0CE18 = 0x8E0CE18;
    g80DD6D2 = 0x80DD6D2;
    g80DD6D7 = 0x80DD6D7;
    g80DD6DC = 0x80DD6DC;
    g80DD6E1 = 0x80DD6E1;
    g80DD6E6 = 0x80DD6E6;
    g80DD6EB = 0x80DD6EB;
    g80DD6FE = 0x80DD6FE;
    g80DD708 = 0x80DD708;
    g80DD712 = 0x80DD712;
    g80DD726 = 0x80DD726;
    g80DD730 = 0x80DD730;
    g80DD73A = 0x80DD73A;
    g80DD744 = 0x80DD744;
    g80DD74A = 0x80DD74A;
    g80DD750 = 0x80DD750;
    g80DD756 = 0x80DD756;
    g80DD75C = 0x80DD75C;
    g80DD768 = 0x80DD768;
    g80DD774 = 0x80DD774;
    g80DD77F = 0x80DD77F;
    g80DD78A = 0x80DD78A;
    g80DD795 = 0x80DD795;
    g80DD7A0 = 0x80DD7A0;
    g80DD7B6 = 0x80DD7B6;
    g80DD7E0 = 0x80DD7E0;
    g80DD6FA = 0x80DD6FA;
    g8E0CE40 = 0x8E0CE40;
    g80DD92E = 0x80DD92E;
    g80DD938 = 0x80DD938;
    g80DD942 = 0x080DD942;
    g80DD97C = 0x080DD97C;
    g80DD980 = 0x080DD980;
    g80DD974 = 0x80DD974;
    g80DD976 = 0x80DD976;
    g80DD978 = 0x80DD978;
    g80DD97A = 0x80DD97A;
    g80DD984 = 0x80DD984;
    g80DD98F = 0x80DD98F;
    g80DD99A = 0x80DD99A;
    g80DD9A5 = 0x80DD9A5;
    g80DD92A = 0x80DD92A;
    g80DD956 = 0x80DD956;
    g80DD960 = 0x80DD960;
    g80DD96A = 0x80DD96A;
    g80DD9B0 = 0x080DD9B0;
    g80DD9C6 = 0x080DD9C6;
    g80DD920 = 0x080DD920;
    g80DD925 = 0x080DD925;
    g8E0CE68 = 0x8E0CE68;
    g80DD816 = 0x80DD816;
    g80DD820 = 0x80DD820;
    g80DD82A = 0x80DD82A;
    g80DD85C = 0x80DD85C;
    g80DD862 = 0x80DD862;
    g80DD868 = 0x80DD868;
    g80DD86E = 0x80DD86E;
    g80DD88C = 0x80DD88C;
    g80DD897 = 0x80DD897;
    g80DD8A2 = 0x80DD8A2;
    g80DD8AD = 0x80DD8AD;
    g80DD8B8 = 0x080DD8B8;
    g80DD8CE = 0x080DD8CE;
    g80DD812 = 0x80DD812;
    g80DD7E0 = 0x080DD7E0;
    g80DD8E4 = 0x080DD8E4;
    g80DD8E9 = 0x080DD8E9;
    g80DD8EE = 0x080DD8EE;
    g80DD8F3 = 0x080DD8F3;
    g80DD8F8 = 0x080DD8F8;
    g80DD902 = 0x080DD902;
    g80DD907 = 0x080DD907;
    g80DD916 = 0x080DD916;
    g80DD91B = 0x080DD91B;
    g80DD668 = 0x80DD668;
    g80DD6B0 = 0x80DD6B0;
    g80DD6B4 = 0x80DD6B4;
    g80DD6B9 = 0x80DD6B9;
    g80DD6BE = 0x80DD6BE;
    g80DD6C3 = 0x80DD6C3;
    g80DD6C8 = 0x80DD6C8;
    g80DD6F0 = 0x80DD6F0;
    g80DD6F5 = 0x80DD6F5;
    g80DDF34 = 0x80DDF34;
    g8FA3558 = 0x8FA3558;
    g80DD670 = 0x80DD670;
    g80DD674 = 0x80DD674;
    g80DD678 = 0x80DD678;
    g80DD698 = 0x80DD698;
    g80DD688 = 0x80DD688;
    g80DD83E = 0x080DD83E;
    g80DD848 = 0x080DD848;
    g80DD852 = 0x080DD852;
    g80DD874 = 0x080DD874;
    g80DD880 = 0x080DD880;
    g8E0CE90 = 0x8E0CE90;
    g8E0CEA0 = 0x8E0CEA0;
    g8E0CEB0 = 0x8E0CEB0;
    g8E0CEC0 = 0x8E0CEC0;
    g8E0CEC8 = 0x8E0CEC8;
    sMothsAbleToEvolve = 0x8E0C6B0;
    sNextMothEvolution = 0x8E0C6B8;
    sPermanentEffects = 0x8E0C6C0;
    g8E0C800 = 0x8E0C800;
    g8E0D954 = 0x8E0D954;
    g8E0D958 = 0x8E0D958;

    gNextUpB_MenuOption = 0x8E0D81A;
    gNextDownB_MenuOption = 0x8E0D81D;
    gNextRightB_MenuOption = 0x8E0D820;
    gNextLeftB_MenuOption = 0x8E0D823;

    g82A8E4C = 0x82A8E4C;
    g82A906C = 0x82A906C;
    g81032A2 = 0x81032A2;
    g8103284 = 0x8103284;
    g8E0DA9C = 0x8E0DA9C;
    g8E0DA56 = 0x8E0DA56;
    g82AD20C = 0x82AD20C;
    g82AD2B6 = 0x82AD2B6;
    gUnk08103284 = 0x8103284;
    g82AD48C = 0x82AD48C;
    g81032D2 = 0x81032D2;
    gE0DA4F = 0x8E0DA4F;
    gUnk8E0DA12 = 0x8E0DA12;
    gUnk8E0DA40 = 0x8E0DA40;
    g8E0DB04 = 0x8E0DB04;
    g8E0DB0C = 0x8E0DB0C;
    g8E11CD0 = 0x8E11CD0;
    g8E0E08C = 0x8E0E08C;
    g8FC4440 = 0x8FC4440;
    g8FC452C = 0x8FC452C;


    g8090B94 = 0x8090B94;
    g8090B98 = 0x8090B98;
    gCardPasswordDigitSprites = 0x8E0119C;
    g80C1DD4 = 0x80C1DD4;
    g80C61B8 = 0x80C61B8;
    g80C58C0 = 0x80C58C0;
    g80C5EF0 = 0x80C5EF0;
    g80C5D70 = 0x80C5D70;
    g80C5840 = 0x80C5840;
    g8E0E0D2 = 0x8E0E0D2;
    g8E0E0AC = 0x8E0E0AC;
    g8FC4618 = 0x8FC4618;
    gE0E0F8 = 0x8E0E0F8;
    gE0E146 = 0x8E0E146;
    gE0DB14 = 0x8E0DB14;
    g8E0E11C = 0x8E0E11C;
    g8E0DFC0 = 0x8E0DFC0;
    g8E0E1D2 = 0x8E0E1D2;
    g8E0E20E = 0x8E0E20E;
    g8E0E284 = 0x8E0E284;
    g8E0E091 = 0x8E0E091;
    g8E0E2A0 = 0x8E0E2A0;
    g8E0E295 = 0x8E0E295;
    g8E0E2B2 = 0x8E0E2B2;
    g8E0E2C4 = 0x8E0E2C4;
    g8E0E2FF = 0x8E0E2FF;
    g8E0E324 = 0x8E0E324;
    g8E0E36C = 0x8E0E36C;
    g8E0E33C = 0x8E0E33C;
    g8E0E354 = 0x8E0E354;
    g8E0E372 = 0x8E0E372;
    g8E0E311 = 0x8E0E311;
    g8E0E37E = 0x8E0E37E;
    g8E0E099 = 0x8E0E099;
    g8E0E0A2 = 0x8E0E0A2;
    g8E0E384 = 0x8E0E384;

    g8E0E428 = 0x8E0E428;
    g8E0E45E = 0x8E0E45E;
    g8E0E494 = 0x8E0E494;
    g8E0E428 = 0x8E0E428;
    g8E0E45E = 0x8E0E45E;

    gMapStates = 0x8103314;
    g8FA31C0 = 0x8FA31C0;
    g8FA3360 = 0x8FA3360;
    g8E0E834 = 0x8E0E834;
    g8E0E838 = 0x8E0E838;
    gE0E83C = 0x8E0E83C;
    gE0E854 = 0x8E0E854;
    gE0E865 = 0x8E0E865;
    g8E0F4F4 = 0x8E0F4F4;
    g8E0F504 = 0x8E0F504;
    g8E0F528 = 0x8E0F528;
    g8E0F540 = 0x8E0F540;
    g8E0F594 = 0x8E0F594;
    g8E0F5E8 = 0x8E0F5E8;
    g8E0F600 = 0x8E0F600;
    g8E0F618 = 0x8E0F618;
    g8E0F65B = 0x8E0F65B;
    g8E0F688 = 0x8E0F688;
    g8E0F69A = 0x8E0F69A;
    g8E0F6AC = 0x8E0F6AC;
    g8E0FD04 = 0x8E0FD04;
    g8E0FD14 = 0x8E0FD14;
    g8E0FD24 = 0x8E0FD24;
    g8E0FD34 = 0x8E0FD34;
    g8E0FD44 = 0x8E0FD44;
    g8E0C940 = 0x8E0C940;
    g8E0CA80 = 0x8E0CA80;
    gCardAttributeStrings = 0x8E0CBC0;
    g8E0CBF0 = 0x8E0CBF0;
    g80C7DDC = 0x80C7DDC;
    g80C7FDC = 0x80C7FDC;
    g80C800E = 0x80C800E;
    g80C9D84 = 0x80C9D84;
    gStartingShopCards = 0x80C9D90;
    g80CA0D7 = 0x80CA0D7;
    g80CA0B4 = 0x80CA0B4;
    g80CA0CD = 0x80CA0CD;
    g80CA0D2 = 0x80CA0D2;
    gNextUpShopConfirmBuySellMenuOption = 0x80CA0E1;
    gNextDownShopConfirmBuySellMenuOption = 0x80CA0E4;
    gNextUpShopSortModeOption = 0x80CA0E7;
    gNextDownShopSortModeOption = 0x80CA0F2;
    gNextLeftShopSortModeOption = 0x80CA0FD;
    gNextRightShopSortModeOption = 0x80CA108;
    g80CA114 = 0x80CA114;
    g80CA5C4 = 0x80CA5C4;
    g80CAA74 = 0x80CAA74;
    g80CDA60 = 0x80CAA60;
    g80CAF24 = 0x80CAF24;
    g80CDC50 = 0x80CDC50;
    g80CDCF0 = 0x80CDCF0;
    g80CDD78 = 0x80CDD78;
    g80CDE10 = 0x80CDE10;
    g80CDE28 = 0x80CDE28;
    g80CB3D4 = 0x80CB3D4;
    g80CDC28 = 0x80CDC28;
    g80CD2A0 = 0x80CD2A0;
    g80CD4A0 = 0x80CD4A0;
    g80CD4C0 = 0x80CD4C0;
    g80CD200 = 0x80CD200;
    g80CD280 = 0x80CD280;
    g80CD1A0 = 0x80CD1A0;
    g80CD1E0 = 0x80CD1E0;
    g80CD6C0 = 0x80CD6C0;
    g80CD778 = 0x80CD778;
    g80CB884 = 0x80CB884;
    g80CC0F4 = 0x80CC0F4;
    g8E1168C = 0x8E1168C;
    g89A7ADE = 0x89A7ADE;
    g89A81DE = 0x89A81DE;
    g89A7F1E = 0x89A7F1E;
    g89A875E = 0x89A875E;
    g89A849E = 0x89A849E;
    g80CC4F4 = 0x80CC4F4;
    g80CCC90 = 0x80CCC90;
    g80CCCF0 = 0x80CCCF0;
    g80CDE7C = 0x80CDE7C;
    g80CDEAC = 0x80CDEAC;
    g80CDE72 = 0x80CDE72;
    g80CDE90 = 0x80CDE90;
    g80CDE96 = 0x80CDE96;
    g80CDE8A = 0x80CDE8A;
    g80CD830 = 0x80CD830;
    g80CDEC4 = 0x80CDEC4;
    g80CF184 = 0x80CF184;
    g80CFE04 = 0x80CFE04;
    g80CEB44 = 0x80CEB44;
    g80CF7C4 = 0x80CF7C4;

    gText_NumTributesRequired = 0x8E0D41C;
    gText_Spaces = 0x8E0D15D;
    gFontTileGlyphs = 0x8E0D1D0;
    gE0D14C = 0x8E0D14C;
    g80F2C30 = 0x80F2C30;
    g8F1B80C = 0x8F1B80C;
    gText_TrapHadNoEffect = 0x8E0D584; /* "[X] was the trap. But it had no effect on [Y] */
    g8E0D5A1 = 0x8E0D5A1;
    g8E0D5A6 = 0x8E0D5A6;
    g8E0D588 = 0x8E0D588;
    g8E0D5B0 = 0x8E0D5B0;
    gText_Facedown = 0x8E0D5C7;
    g8E0D617 = 0x8E0D617;
    g80F30E0 = 0x80F30E0;
    gText_Deckcards = 0x8E0D668;
    gText_DetailsTurnEndDiscard = 0x8E0D753;
    g80F13D0 = 0x80F13D0;
    g80B9620 = 0x80B9620;
    g80B96AA = 0x80B96AA;
    g8E00AEC = 0x8E00AEC;
    g8E00AF7 = 0x8E00AF7;
    g8E00B02 = 0x8E00B02;
    g8E00B0D = 0x8E00B0D;
    g8E00B18 = 0x8E00B18;
    g8E00B23 = 0x8E00B23;
    g80B96B8 = 0x80B96B8;
    g80B96BC = 0x80B96BC;
    g80BE630 = 0x80BE630;
    g80BE631 = 0x80BE631;
    g80BE632 = 0x80BE632;
    g8A31F24 = 0x8A31F24;
    g8A32D34 = 0x8A32D34;
    g8A351EC = 0x8A351EC;
    g8A3581C = 0x08A3581C;
    g8A3569C = 0x8A3569C;
    g8A3617C = 0x08A3617C;
    g8A3875C = 0x08A3875C;
    g8A38C0C = 0x08A38C0C;
    g8A38D8C = 0x08A38D8C;
    g80DE004 = 0x080DE004;
    g80DE194 = 0x080DE194;
    g80DE400 = 0x080DE400;
    g80DE4C4 = 0x080DE4C4;
    g80DE50C = 0x080DE50C;
    g80DE724 = 0x080DE724;
    g80DE990 = 0x080DE990;
    g80DD7CC = 0x080DD7CC;
    g80DD7D1 = 0x080DD7D1;
    g80DD7D6 = 0x080DD7D6;
    g80DD7DB = 0x080DD7DB;
    g80DD7E0 = 0x080DD7E0;
    g80DD7FE = 0x080DD7FE;
    g80DD803 = 0x080DD803;
    g80DD808 = 0x080DD808;
    g80DD80D = 0x080DD80D;
    g8A323D4 = 0x08A323D4;
    g8A3BCD4 = 0x8A3BCD4;
    g8A323D4 = 0x08A323D4;
    g8A32884 = 0x08A32884;
    g80DD9DC = 0x80DD9DC;
    g8E116BC = 0x8E116BC;
    g8E0D814 = 0x8E0D814;
    g8E0D922 = 0x8E0D922;
    g8E0D926 = 0x8E0D926;
    g8E0D92A = 0x8E0D92A;
    g8E0D92E = 0x8E0D92E;
    g80F1880 = 0x80F1880;
    gText_AttackDefendTributeEffect = 0x8E0D828;
    g8E0D91A = 0x8E0D91A;
    g80F1D30 = 0x80F1D30;
    g8E0D97C = 0x8E0D97C;
    g8E0D998 = 0x8E0D998;
    g8E17F70 = 0x8E17F70;
    g89A781C = 0x89A781C;
    g8E116EE = 0x8E116EE;
    g8E11720 = 0x8E11720;
    g89A77DC = 0x89A77DC;
    g89A8CDE = 0x89A8CDE;
    g89A8A1E = 0x89A8A1E;
    g89A7BDE = 0x89A7BDE;
    g8E0CD9C = 0x8E0CD9C;
    gText_ReplaceSaveData = 0x80DD498;
    g8E0CDA4 = 0x8E0CDA4;
    g8E0CDA4 = 0x8E0CDA4;
    g8E0CDA4 = 0x8E0CDA4;
    g8E0CDA4 = 0x8E0CDA4;
    g8E0CDA4 = 0x8E0CDA4;
    g8E0CDA0 = 0x8E0CDA0;
    g8E0CDB0 = 0x8E0CDB0;
    g8E0CDB4 = 0x8E0CDB4;
    g8E0CD80 = 0x8E0CD80;
    g8E0CDA8 = 0x8E0CDA8;
    g8E0CDAC = 0x8E0CDAC;
    gSortRangeStack = 0x8E0CC24;
    g80D29D0 = 0x80D29D0;
    g8AFBD0C = 0x8AFBD0C;
    g8AFBDE4 = 0x8AFBDE4;
    g80D2D00 = 0x80D2D00;
    g80F31D0 = 0x80F31D0;
    g80F543C = 0x80F543C;
    g80F7AE8 = 0x80F7AE8;
    g80FA27C = 0x80FA27C;
    g80FC7FC = 0x80FC7FC;
    g80FE9D8 = 0x80FE9D8;
    g8100C88 = 0x8100C88;
    g80F4B08 = 0x80F4B08;
    g80F71B4 = 0x80F71B4;
    g80F9948 = 0x80F9948;
    g80FBEC8 = 0x80FBEC8;
    g80FE0A4 = 0x80FE0A4;
    g8100354 = 0x8100354;
    g81024F0 = 0x81024F0;

    g80F4AA8 = 0x80F4AA8;
    g80F7154 = 0x80F7154;
    g80F98E8 = 0x80F98E8;
    g80FBE68 = 0x80FBE68;
    g80FE044 = 0x80FE044;
    g81002F4 = 0x81002F4;
    g8102490 = 0x8102490;
    g8E00DDA = 0x8E00DDA;
    g80BE634 = 0x80BE634;

    gE00DF4 = 0x8E00DF4;
    gE00DF8 = 0x8E00DF8;
    gE00DFC = 0x8E00DFC;
    gE00E00 = 0x8E00E00;
    gE00E04 = 0x8E00E04;
    gE00E08 = 0x8E00E08;
    gE00E0C = 0x8E00E0C;
    gE00E10 = 0x8E00E10;
    gE00E14 = 0x8E00E14;
    gE00E18 = 0x8E00E18;
    gE00E1C = 0x8E00E1C;
    gE00E20 = 0x8E00E20;
    gE00E24 = 0x8E00E24;
    gE00E28 = 0x8E00E28;
    gE00E2C = 0x8E00E2C;
    g80AE6D0 = 0x80AE6D0;
    g8DFF4B4 = 0x8DFF4B4;
    g8DFF4BF = 0x8DFF4BF;
    g8DFF4CA = 0x8DFF4CA;
    g8DFF4D5 = 0x8DFF4D5;
    g8091CA8 = 0x8091CA8;
    g8091D28 = 0x8091D28;
    g8DFB610 = 0x8DFB610;
    g8DFB61B = 0x8DFB61B;
    g8DFB626 = 0x8DFB626;
    g8DFB631 = 0x8DFB631;
    g8DFB63C = 0x8DFB63C;
    g8DFB647 = 0x8DFB647;

    g84D6BB0 = 0x84D6BB0;
    g84D9B64 = 0x84D9B64;
    g84DACDC = 0x84DACDC;
    g84DE050 = 0x84DE050;
    g84DF1C8 = 0x84DF1C8;
    g84E2698 = 0x84E2698;

    g84D9184 = 0x84D9184;
    g84DA2FC = 0x84DA2FC;
    g84DD670 = 0x84DD670;
    g84DE7E8 = 0x84DE7E8;
    g84E1CB8 = 0x84E1CB8;
    g84E2E34 = 0x84E2E34;

    g84D9984 = 0x84D9984;
    g84DAAFC = 0x84DAAFC;
    g84DDE70 = 0x84DDE70;
    g84DEFE8 = 0x84DEFE8;
    g84E24B8 = 0x84E24B8;
    g84E3634 = 0x84E3634;

    /* Vanilla image ends here in the retail ROM layout: the following
     * bytes (voice/music PCM at 0x08FE3400+) are owned by data/data6.o
     * (.data section above, incbin from baserom), not by append regions. */
    __append_end = .;

    /* Discard everything not specifically mentioned above. */
    /DISCARD/ :
    {
        *(*);
    }
}
