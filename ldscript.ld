OUTPUT_ARCH(arm)

UNK2C5 = 0x2C5;
UNK12 = 0x12;
gMaxLines = 0x00000000;

SECTIONS
{
    /* bss*/
    gPaletteBuffer = 0x02000000;
    gBgVram = 0x02000400;
    gVr = 0x02000400;
    gVramBuffer = 0x02000400;
    gOamBuffer = 0x02018400;
    gSharedMem = 0x02018800;
    /*^these are possibly defined in share.c, because the next symbol is gVBlankCallback, which is in that file*/

    gVBlankCallback = 0x201CB20;
    gHBlankCallback = 0x201CB24;
    gSerialInterruptCallback = 0x201CB28;
    gTimer3InterruptCallback = 0x201CB2C;


    gTypeIconTileBuffer = 0x0201CB30;
    gTypeIconPaletteBuffer = 0x0201CB34;

    . = 0x0201CB38;
    .bss : {
      src/card.o(.bss);
      src/duel/ai.o(.bss);
      src/monster_attack_screen.o(.bss);
      src/deck_menu.o(.bss);
    }

    /*
    sUnusedByteA = 0x0201CB38;
    sUnusedSignedByteA = 0x0201CB39;

    sCurrentSpellEffectId = 0x201CB3C;
    sUnusedSpellEffectId = 0x201CB40;
    sCurrentMonsterEffectId = 0x201CB44;

    gUnusedMarker01 = 0x201CB50;
    */


    gCurrentPageIndex = 0x201CB58;
    gNumPages = 0x201CB59;
    gPageTileBuffers = 0x201CB60;
    gCopyrightBlendTimer = 0x0201EE60;
    gCopyrightBlendValue = 0x0201EE61;
    gDelayTimer = 0x201EE68;
    gCardNameWorkingBuffer = 0x201EE70;
    gCardNameRenderBuffer = 0x201EEE0;
    gScriptNameBuffer = 0x201EF50;
    gScriptNameBackup = 0x201EFC0;

    . = 0x02020A00;
    .ewram : {
      *libgcc.a:*o(.bss);
    }

    gSinCosScaled = 0x2020C00;

    gWorldMapPrevLocation = 0x02020DC8;
    gWorldMapDestLocation = 0x02020DCC;
    gWorldMapUnlockStage = 0x02020DD0;

    gPlayerName = 0x02020DE0;


    gRepeatedOrNewButtons = 0x02020DF4;
    gPressedButtons = 0x02020DF8; /* TODO: rename to gButtons */
    gNewButtons = 0x02020DFC;
    gSerialStatus = 0x2020E00;
    gRepeatedButtonsCounter = 0x2020E04;

    gTrunkMenu = 0x02020E10;
    gTotalCardQty = 0x02021460;
    gTrunkCardQty = 0x02021790;
    gTrunkMenuSnapshot = 0x02021AB4;


    gStatMod = 0x02021AC0;
    gCardInfo = 0x02021AD0;
    gShopSelectedCard = 0x2021AF0;
    gAnte = 0x02021B04;

    gDigitBufferA = 0x2021B10;
    gDigitBufferB = 0x2021B50;
    gDigitMergedBuffer = 0x2021B90;
    gDigitBufferU64 = 0x2021BE0;
    gAICommandIndex = 0x02021BF8;
    sAI_Command = 0x02021C00;
    gHideEffectText = 0x02021C08;
    gCardEffectTextData = 0x02021C10;
    gDeckCapacity = 0x02021C1C;
    gDuelistLevel = 0x02021C20;
    gDeckMenu = 0x02021C30;
    gGodCardRemovalFlag = 0x02021C8C;
    gDebugSlotTable = 0x2021C90;
    gLanguage = 0x02021CF8;
    gDigitValue = 0x02021D00;
    gOamTileIndex = 0x02021D04;
    gDuelData = 0x02021D10;

    gMapWalkFlags = 0x2021D6C;

    gLinkDuelExpectedDeckCapacity = 0x02021D70;
    gLinkDuelFlags = 0x02021D80;
    gLinkSendState = 0x02021D98;
    gLinkRecvState = 0x02021D9C;


    gLinkDuelMenuData = 0x02021DA0;

    sGameMenuData = 0x02021DB0;

    gDuelistStatus = 0x02021DB8;

    gCardPasswordDigits = 0x02021DC0;

    /*menu_input (menu_button_input?)*/
    gInputRepeatTimer = 0x02021DC8;
    gFilteredInput = 0x02021DCC;




    gMoney = 0x2021DD0;

    /*???*/
    gSavedFlags = 0x2021DD8;

    /*permanent_effect but also used in turn_effect (might be one file)*/
    gActiveEffect = 0x2021DE0;

    /*card_shop*/
    gShopCardQty = 0x2021DF0;
    gShopTempCardQty = 0x2022120;
    sCardShop = 0x2022450;
    gPlayerTempCardQty = 0x2022B80;


    gSerialSiocntCopy = 0x02022EA8;

    /*card_sort*/
    gCardSortContext = 0x02022EB0;

    /*trade_menu*/
    gTradeState = 0x02022EC0;
    gTradeSendStaging = 0x20231E1;
    gTradeMenuPhase = 0x2023E68;
    gTradeCursorStateA = 0x2023E69;
    gTradeCursorStateC = 0x2023E79;
    gTradeCursorStateB = 0x2023E71;
    gTradeCursorState = 0x2023E7B;


    sActionData = 0x02023E80;
    gBattleResultData = 0x02023EA0;
    gDuel = 0x02023EC0;
    gTurnDuelistBattleState = 0x02023FC0;
    gTurnZones = 0x02023FD0;
    gFixedZones = 0x2024040;
    gTurnHands = 0x20240B0;
    gSelectedCard = 0x20240D8;
    gIsPlayerTurnOver = 0x20240E0;
    gDuelBackgroundRow = 0x20240E4;
    gDuelDecks = 0x20240F0;
    gDeckMenuCardBuffer = 0x2024144;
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

    gScriptPositionBuffer = 0x20244BC;

    gFlags = 0x20244D0;

    sPasswordData = 0x2024510;
    gPasswordFlagsA = 0x2024520;
    gPasswordFlagsB = 0x2024588;
    gPasswordFlagsC = 0x202458C;
    gPasswordDigitIndex = 0x2024590;

    /* rng */
    gLfsrState = 0x2024594;
    gLfsrStateBackup = 0x2024598;


    gTrapEffectData = 0x020245A0;
    gWhoseTurn = 0x020245A8;
    gSaveAccessFunc = 0x20245AC;
    gDigitBufferU16 = 0x2021BD0;
    gMusicPlayerInfo = 0x2025840;

    /* IntrMain IWRAM copy (0x800 bytes). Vanilla address; HQ mixer runs from MixerBuffer instead. */
    gSoundMainIwramCopy = 0x03000000;
    gIntrMainBuffer = 0x03000400;
    gInterruptHandlerTable = 0x3000C00;
    gLinkState = 0x03000C38;
    gLinkSyncByte = 0x03000C6C;
    gLinkSendBuffer = 0x03000C78;
    gLinkRecvBuffer = 0x03001078;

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
        src/code_8004D7C.o(.text_8004D7C);
        src/code_8004DE0.o(.text_8004DE0);
        src/cutscene.o(.text2);
        src/world_map.o(.text);
        src/code_80052E4.o(.text_80052E4);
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
        src/code_8006C60.o(.text_8006C60);
        asm/naming_screen.o(.text_after_8006B40);
        src/naming_screen.o(.text_8006E84);
        asm/naming_screen.o(.text_after_8006E84);
        src/naming_screen.o(.text_8007068);
        src/naming_screen.o(.text_80072A8);
        src/naming_screen.o(.text_8007350);
        asm/naming_screen.o(.text_after_80072A8);
        src/naming_screen.o(.text_80074CC);
        asm/naming_screen.o(.text_after_80074CC);
        src/naming_screen.o(.text_800759C);
        asm/naming_screen.o(.text_after_ClearPlayerName);
        src/naming_screen.o(.text_80075B0);
        src/status_menu.o(.text_80075DC);
        src/status_menu.o(.text_80079C4);
        src/status_menu.o(.text_8007AB8);
        src/status_menu.o(.text_8007BB0);
        src/code_8007CA0.o(.text_8007CA0);
        src/status_menu.o(.text_8007DE4);
        src/status_menu.o(.text_8007EA8);

        /* SDK\src\samples\functional_sample\share.c */
        src/code_8008030.o(.text);


        src/trunk.o(.text);
        src/code_8009A94.o(.text_8009A94);
        asm/code_8009228.o(.text);
        src/code_8009E3C.o(.text_8009E3C);
        asm/code_8009228.o(.text_after_8009E3C);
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

        src/duel_trunk_menu.o(.text_800CFD0);

        asm/code1.o(.text);
        src/duel_trunk_menu.o(.text_800D368);
        asm/code1.o(.text_after_800D368);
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
        src/deck_menu.o(.text_801EB4C);
        asm/code2.o(.text_after_801E9EC);
        src/code_801EF30.o(.text);
        src/code_22.o(.text);

        src/main.o(.text);
        src/duel/exodia.o(.text);
        src/text.o(.text);
        src/duel/duel_main.o(.text);
        src/duel/duel_main.o(.textsub8023544);
        asm/code3.o(.text);
        src/duel/duel_main.o(.textsub8023634);
        src/duel/duel_main.o(.textsub8023720);
        src/duel/duel_main.o(.textsub8023788);
        asm/code3.o(.text_after_8023720);
        src/duel/duel_main.o(.textsub802382C);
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
        src/duel/duel_main.o(.textsub8023E60);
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
        src/code_8024B94.o(.text_8024B94);
        src/code_8024C88.o(.text_8024C88);
        src/code_8024D40.o(.text_8024D40);
        asm/main_menu.o(.text_after_8024D40);
        src/code_8024D40.o(.text_8024DF8);
        asm/main_menu.o(.text_after_FadeToBlack);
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
        src/main_menu.o(.text_80250A8);
        asm/main_menu.o(.text_after_80250A8);
        src/main_menu.o(.text_8025108);
        asm/main_menu.o(.text_after_8025108);
        src/main_menu.o(.text_8025168);
        asm/main_menu.o(.text_after_8025168);
        src/main_menu.o(.text_802516C);
        asm/main_menu.o(.text_after_802516C);
        src/main_menu.o(.text_8025170);
        asm/main_menu.o(.text_after_8025170);
        src/main_menu.o(.text_80251D8);
        asm/main_menu.o(.text_after_80251D8);
        src/main_menu.o(.text_8025228);
        src/main_menu.o(.text_8025260);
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
        src/code_8030B14.o(.text_8030D70);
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
        src/code_8030B14.o(.text4_8031208);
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
        src/trade_menu.o(.text4_8031880);
        asm/code3.o(.text4_after_80317D4);
        src/code_8030B14.o(.text4_8031A44);
        src/trade_menu.o(.text4_8031C24);
        asm/code3.o(.text4_after_8031C24);
        src/code_8030B14.o(.text4_8031E20);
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
        src/code_8030B14.o(.text_8032558);
        asm/code3.o(.text_after_8032558);
        src/code_8030B14.o(.text_8032598);
        asm/code3.o(.text_after_8032598);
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
        src/card_sort.o(.text5_8034994);
        src/card_sort.o(.text_8034A38);
        asm/code3.o(.text_after_SortCardsAccordingToContext);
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
        src/card_sort.o(.text_8034D90);
        src/card_sort.o(.text_8034DC4);
        src/card_sort.o(.text_8034DE8);
        asm/code3.o(.text_after_ClearSortRangeStack);
        src/card_sort.o(.text_8034DF8);
        src/card_sort.o(.text_8034E1C);
        src/code_8034E30.o(.text);
        src/title_screen.o(.text);
        src/trade_menu.o(.text);
        src/trade_menu.o(.text6_8038F1C);
        src/trade_menu.o(.text6_80390B8);
        src/trade_menu.o(.text6_803912C);
        src/trade_menu.o(.text6_80391F8);
        src/trade_menu.o(.text6_8039308);
        asm/code3.o(.text6_after_8039308);
        src/trade_menu.o(.text6_8039534);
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
        src/trade_menu.o(.text_803A520);
        asm/code3.o(.text_after_803A520);
        src/trade_menu.o(.text_803A544);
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
        src/trade_menu.o(.text_803AB94);
        src/trade_menu.o(.text6_803AC2C);
        src/trade_menu.o(.text6_803ACC4);
        asm/code3.o(.text6_after_803ACC4);
        src/trade_menu.o(.text6_803AE50);
        src/trade_menu.o(.text6_803B0E4);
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
        src/trade_menu.o(.text_803B820);
        asm/code3.o(.text_after_803B820);
        src/trade_menu.o(.text_803B8A8);
        asm/code3.o(.text_after_803B8A8);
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
        src/trade_menu.o(.text_803BF50);
        asm/code3.o(.text_after_803BF50);
        src/trade_menu.o(.text_803BF74);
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
        src/trade_menu.o(.text_803C624);
        asm/code3.o(.text_after_803C624);
        src/trade_menu.o(.text6_803C6BC);
        asm/code3.o(.text6_after_803C6BC);
        src/trade_menu.o(.text6_803C754);
        asm/code3.o(.text6_after_803C754);
        src/trade_menu.o(.text6_803C8E0);
        asm/code3.o(.text6_after_803C8E0);
        src/code_803CB74.o(.text6_803CB74);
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
        src/trade_menu.o(.text_803D2A8);
        asm/code3.o(.text_after_803D2A8);
        src/trade_menu.o(.text_803D324);
        src/trade_menu.o(.text_803D3A0);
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
        src/trade_menu.o(.text6_803D768);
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
        src/trade_menu.o(.text_803DA30);
        asm/code3.o(.text_after_803DA30);
        src/trade_menu.o(.text_803DA54);
        asm/code3.o(.text_after_803DA54);
        src/trade_menu.o(.text6_803DA78);
        asm/code3.o(.text6_after_803DA78);
        src/trade_menu.o(.text6_803DA98);
        asm/code3.o(.text6_after_803DA98);
        src/trade_menu.o(.text_803DAB8);
        asm/code3.o(.text_after_803DAB8);
        src/trade_menu.o(.text6_803DAD8);
        src/trade_menu.o(.text6_803DB1C);
        src/trade_menu.o(.text6_803DD68);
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
        src/trade_menu.o(.text6_803E290);
        src/trade_menu.o(.text6_803E2C0);
        src/trade_menu.o(.text6_803E2F4);
        asm/code3.o(.text6_after_803E254);
        src/trade_menu.o(.text_803E338);
        asm/code3.o(.text_after_803E338);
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
        src/trade_menu.o(.text_803EC78);
        asm/code3.o(.text_after_803EC78);
        src/trade_menu.o(.text_803EC8C);
        asm/code3.o(.text_after_803EC8C);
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
        src/code_8044E50.o(.text_8044F80);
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
        src/code_80584B4.o(.text_8058D54);
        asm/code_80584B4.o(.text_after_8058D54);
        src/code_80584B4.o(.text_8058E20);
        asm/code_80584B4.o(.text_after_8058E20);
        src/code_80584B4.o(.text_80594D0);
        asm/code_80584B4.o(.text_after_80594D0);
        src/code_8059520.o(.text_8059520);
        asm/code_80584B4.o(.text_after_8059520);
        src/code_8059520.o(.text_8059584);
        asm/code_80584B4.o(.text_after_8059584);
        src/code_8059588.o(.text_8059588);
        asm/code_80584B4.o(.text_after_8059588);
        src/m4a_new.o(.text_80595A4);
        asm/code_80584B4.o(.text_after_MPlayFadeOut);
        src/code_80584B4.o(.text_80595C4);
        asm/code_80584B4.o(.text_after_80595C4);
        src/m4a_new.o(.text_805963C);
        asm/code_80584B4.o(.text_after_m4aSoundMain);
        src/m4a_old.o(.text_8059648);
        asm/code_80584B4.o(.text_after_m4aSongNumStart);
        src/m4a_old.o(.text_8059674);
        asm/code_80584B4.o(.text_after_m4aSongNumStartOrChange);
        src/m4a_old.o(.text_80596C0);
        asm/code_80584B4.o(.text_after_80596C0);
        src/m4a_old.o(.text_8059714);
        asm/code_80584B4.o(.text_after_m4aSongNumStop);
        src/m4a_old.o(.text_8059748);
        asm/code_80584B4.o(.text_after_8059748);
        src/code_80584B4.o(.text_805977C);
        asm/code_80584B4.o(.text_after_805977C);
        src/m4a_new.o(.text_80597A8);
        asm/code_80584B4.o(.text_after_80597A8);
        src/m4a_new.o(.text_80597B4);
        asm/code_80584B4.o(.text_after_80597B4);
        src/m4a_new.o(.text_80597E0);
        asm/code_80584B4.o(.text_after_m4aMPlayFadeOut);
        src/m4a_new.o(.text_80597F0);
        asm/code_80584B4.o(.text_after_80597F0);
        src/m4a_new.o(.text_8059810);
        asm/code_80584B4.o(.text_after_8059810);
        src/m4a_new.o(.text_8059838);
        asm/code_80584B4.o(.text_after_8059838);
        src/code_80584B4.o(.text_8059880);
        asm/code_80584B4.o(.text_after_8059880);
        src/code_80584B4.o(.text_805999C);
        asm/code_80584B4.o(.text_after_805999C);
        src/code_80584B4.o(.text_80599B0);
        asm/code_80584B4.o(.text_after_80599B0);
        src/code_80599C4.o(.text_80599C4);
        src/code_80599C4.o(.text_8059ABC);
        asm/code_80584B4.o(.text_after_8059ABC);
        src/code_80599C4.o(.text_8059B60);
        asm/code_80584B4.o(.text_after_m4aSoundMode);
        src/code_80599C4.o(.text_8059BF8);
        asm/code_80584B4.o(.text_after_8059BF8);
        src/code_80599C4.o(.text_8059C4C);
        src/code_80584B4.o(.text_8059CC8);
        src/code_80584B4.o(.text_8059D04);
        src/code_8059D7C.o(.text_8059D7C);
        asm/code_80584B4.o(.text_after_8059D04);
        src/m4a_new.o(.text_8059E60);
        asm/code_80584B4.o(.text_after_m4aMPlayStop);
        src/code_8059EA0.o(.text_8059EA0);
        src/code_8059F68.o(.text_8059F68);
        asm/code_80584B4.o(.text_after_8059EA0);
        asm/code_80584B4.o(.text_after_8059CC8);
        src/code_80584B4.o(.text_805A01C);
        asm/code_80584B4.o(.text_after_805A01C);
        src/code_805A0C4.o(.text_805A0C4);
        src/code_805A114.o(.text_805A114);
        src/code_805A17C.o(.text_805A17C);
        asm/code_80584B4.o(.text_after_805A0C4);
        src/code_805A5F0.o(.text_805A5C8);
        src/code_805A5F0.o(.text_805A5F0);
        asm/code_80584B4.o(.text_after_805A5F0);
        src/code_805A5F0.o(.text_805A658);
        asm/code_80584B4.o(.text_after_805A658);
        src/code_805A5F0.o(.text_805A6CC);
        asm/code_80584B4.o(.text_after_805A6CC);
        src/code_805A734.o(.text_805A734);
        asm/code_80584B4.o(.text_after_805A734);
        src/m4a_old.o(.text_805A754);
        asm/code_80584B4.o(.text_after_805A754);
        src/m4a_old.o(.text_805A7C8);
        asm/code_80584B4.o(.text_after_805A7C8);
        src/m4a_old.o(.text_805A83C);
        asm/code_80584B4.o(.text_after_ply_memacc);
        src/code_805A994.o(.text_805A994);
        asm/code_80584B4.o(.text_after_805A994);
        src/code_805A994.o(.text_805A9B4);
        asm/code_80584B4.o(.text_after_805A9B4);
        src/code_805A994.o(.text_805A9C8);
        src/code_805A994.o(.text_805AA10);
        asm/code_80584B4.o(.text_after_805AA10);
        src/code_805A994.o(.text_805AA24);
        asm/code_80584B4.o(.text_after_805AA24);
        src/code_805A994.o(.text_805AA38);
        asm/code_80584B4.o(.text_after_805AA38);
        src/code_805A994.o(.text_805AA4C);
        asm/code_80584B4.o(.text_after_805AA4C);
        src/code_805A994.o(.text_805AA60);
        asm/code_80584B4.o(.text_after_805AA60);
        src/code_805A994.o(.text_805AA74);
        asm/code_80584B4.o(.text_after_805AA74);
        src/code_805A994.o(.text_805AA80);
        asm/code_80584B4.o(.text_after_805AA80);
        src/code_805A994.o(.text_805AA8C);
        asm/code_80584B4.o(.text_after_805AA8C);
        src/code_805A994.o(.text_805AAA0);
        asm/code_80584B4.o(.text_after_805AAA0);
        src/code_805A994.o(.text_805AAB4);
        asm/code_80584B4.o(.text_after_805AAB4);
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
        src/duel/code_8043EF4.o(.rodata);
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
















    /* Vanilla image ends here in the retail ROM layout: the following
     * bytes (voice/music PCM at 0x08FE3400+) are owned by data/data6.o
     * (.data section above, incbin from baserom), not by append regions. */
    __append_end = .;








    gNextUpOptionLowLevelAnteWarningPrompt = 0x08DFF4A4;
    gNextDownOptionLowLevelAnteWarningPrompt = 0x08DFF4A6;
    gNoAntePromptCursorUp = 0x08DFF4AC;
    gNoAntePromptCursorDown = 0x08DFF4AE;
    gWorldMapDestinations = 0x08E0D9C4;
    gUnusedMarker04 = 0x082AD06C;
    gAIPriorityUpdateFuncs = 0x08DFF74C;
    sNumRequiredTributes = 0x08E0D9B4;
    gSpellAfterActivationEffects = 0x08DFFA48;
    gSpellPreActivationEffects = 0x08DFF7F0;
    gMonsterPostActionEffects = 0x08E00330;
    gMonsterPreActivationEffects = 0x08E00150;
    gBoardIdTable = 0x08E0D08C;
    gAiCheckTableD = 0x08E00534;
    gAiCheckTableC = 0x08E00538;
    gAiCheckTableB = 0x08E0053F;
    gAiCheckTableA = 0x08E00546;
    gAED58 = 0x080AED58;
    gB0AE8 = 0x080B0AE8;
    gB0B18 = 0x080B0B18;
    gAiInitialCheckFuncs = 0x08E00550;
    gChecksumTableB = 0x080B0B20;
    gChecksumTableA = 0x080B0C20;
    gCardEffectTextFuncs = 0x08E00AA4;
    gDeckSubmenuCursorB = 0x08E00AD4;
    gDeckSubmenuCursorA = 0x08E00AD6;
    gSubmenuCursorOamB = 0x08E00AD8;
    gSubmenuCursorOamA = 0x08E00ADB;
    gCardSortModeTableC = 0x08E00AE0;
    gCardXTable = 0x08E0D954;
    gCardScrollYTable = 0x08E0D958;
    gNextUpB_MenuOption = 0x08E0D81A;
    gNextDownB_MenuOption = 0x08E0D81D;
    gNextRightB_MenuOption = 0x08E0D820;
    gNextLeftB_MenuOption = 0x08E0D823;
    gUnusedMarker02 = 0x082A8E4C;
    gUnusedMarker03 = 0x082A906C;
    gUnusedMarker10 = 0x08E0DA9C;
    gUnusedMarker09 = 0x08E0DA56;
    gSpritePaletteNums = 0x082AD20C;
    gReactionBubblePaletteNums = 0x082AD2B6;
    gFieldIndexTable = 0x08E0DA4F;
    gRomData_003 = 0x08E0DA12;
    gDirectionFrameOffsets = 0x08E0DA40;
    gObjectTouchOffsetX = 0x08E0DB04;
    gObjectTouchOffsetY = 0x08E0DB0C;
    gEffectParamTable = 0x08E0E08C;
    gSlashSymbolTiles = 0x08090B94;
    gStringTilesD = 0x08090B98;
    gDarkenIndexRamp = 0x08E0E0D2;
    gBlendListD = 0x08E0E0AC;
    gBldAlphaTable = 0x08E0E0F8;
    gEffectTileFlags = 0x08E0E146;
    gAnimTripleTable = 0x08E0DB14;
    gPaletteIndexListE = 0x08E0E11C;
    gEffectFrameSequence = 0x08E0DFC0;
    gEffectSwapFrameTable = 0x08E0E1D2;
    gEffectDarkenListA = 0x08E0E20E;
    gEffectDarkenListB = 0x08E0E284;
    gEffectBlendListA = 0x08E0E091;
    gEffectDarkenListD = 0x08E0E2A0;
    gEffectStepTable = 0x08E0E295;
    gEffectDarkenListC = 0x08E0E2B2;
    gEffectFlagList = 0x08E0E2C4;
    gPaletteIndexListD = 0x08E0E2FF;
    gSceneTilesets = 0x08E0E324;
    gTilesetOffsets = 0x08E0E36C;
    gSceneTilemaps = 0x08E0E33C;
    gScenePalettes = 0x08E0E354;
    gTilemapOffsets = 0x08E0E372;
    gPaletteIndexListC = 0x08E0E311;
    gDarkenPaletteOffsets = 0x08E0E37E;
    gEffectBlendListB = 0x08E0E099;
    gPaletteIndexListF = 0x08E0E0A2;
    gText_NumTributesRequired = 0x08E0D41C;
    gText_Spaces = 0x08E0D15D;
    gFontTileGlyphs = 0x08E0D1D0;
    gBlankTextTiles = 0x08E0D14C;
    gText_TrapHadNoEffect = 0x08E0D584;
    gBg2OffsetThresholdsB = 0x08E0D5A1;
    gBg2OffsetThresholds = 0x08E0D5A6;
    gBoardActionTable = 0x08E0D588;
    gDigitCharStrings = 0x08E0D5B0;
    gText_Facedown = 0x08E0D5C7;
    gStringTilesB = 0x08E0D617;
    gText_Deckcards = 0x08E0D668;
    gText_DetailsTurnEndDiscard = 0x08E0D753;
    gTileClearOffsetsB = 0x08E0D814;
    gUnusedMarker05 = 0x08E0D922;
    gUnusedMarker06 = 0x08E0D926;
    gUnusedMarker07 = 0x08E0D92A;
    gUnusedMarker08 = 0x08E0D92E;
    gText_AttackDefendTributeEffect = 0x08E0D828;
    gTileClearOffsetsA = 0x08E0D91A;
    gFieldTilemaps = 0x08E0D97C;
    gFieldPalettes = 0x08E0D998;
    gTrunkCursorNavD = 0x08DFF4B4;
    gTrunkCursorNavC = 0x08DFF4BF;
    gTrunkCursorNavB = 0x08DFF4CA;
    gTrunkCursorNavA = 0x08DFF4D5;

    /* Discard everything not specifically mentioned above. */
    /DISCARD/ :
    {
        *(*);
    }
}
