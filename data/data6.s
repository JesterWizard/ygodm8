    .section .data
    .global gOverworldEntitySprites //overworld sprite pointers
gOverworldEntitySprites:
    .4byte YugiUnused_todo
    .4byte Yugi
    .4byte Atem
    .4byte Seto
    .4byte Joey
    .4byte Marik
    .4byte Ishizu
    .4byte Mai
    .4byte SolomonUnused_todo
    .4byte JoeyRunning_todo
    .4byte Tea
    .4byte Solomon
    .4byte Lumis
    .4byte Umbra
    .4byte Strings
    .4byte Seeker
    .4byte Arkana
    .4byte Espa
    .4byte Weevil
    .4byte Rex
    .4byte Mako
    .4byte Bonz
    .4byte Bakura
    .4byte Para
    .4byte Dox
    .4byte Player
    .4byte NeoGhoul
    .4byte MimicOfDoom
    .4byte PuppeteerOfDoom
    .4byte Panik
    .4byte MillenniumGuardian
    .4byte Pegasus
    .4byte Shadi
    .4byte Roland
    .4byte EspaBiggerBrother_todo
    .4byte EspaLittleBrother_todo
    .4byte TSC_Blue_Eyes_todo
    .4byte TSC_Slifer_todo
    .4byte TSC_Ra_todo
    .4byte Chevalier
    .4byte s40
    .4byte Invisible
    .4byte Takeshi
    .4byte s43
    .4byte s44
    .4byte s45
    .4byte DuelExpressConductor
    .4byte s47
    .4byte s48
    .4byte Tristan
    .4byte s50
    .4byte s51
    .4byte s52
    .4byte s53
    .4byte Duke
    .4byte Mokuba
    .4byte Serenity
    .4byte Lucky
    .4byte s58
    .4byte s59
    .4byte TSC_Red_Eyes_todo
    .4byte TSC_Flame_Swordsman_todo
    .4byte s62
    .4byte BanditKeith
    .4byte S64
    .4byte s65
    .4byte JeanClaudeMagnum
    .4byte s67
    .4byte s68
    .4byte s69
    .4byte s70
    .4byte s71
    .4byte s72
    .4byte s73
    .4byte s74
    .4byte s75
    .4byte s76
    .4byte s77
    .4byte s78
    .4byte s79
    .4byte s80
    .4byte s81
    .4byte s82
    .4byte s83
    .4byte s84
    .4byte s85
    .4byte s86
    .4byte s87
    .4byte s88
    .4byte PlayerRunning
    .4byte YugiRunning_todo
    .4byte s91
    .4byte s92
    .4byte s93
    .4byte s94
    .4byte s95
    .4byte s96
    .4byte Paradox
    .4byte Noah
    .4byte MonkeyRobot
    .4byte Rebecca
    .4byte s101
    .4byte s102
    .4byte NightmarePenguin_entities
    .4byte DeepseaWarrior
    .4byte RoboticKnight
    .4byte JudgeMan
    .4byte Jinzo_entities
    .4byte Kaibaman
    .4byte JohnnySteps
    .4byte Arthur
    .4byte s111
    .4byte s112
    .4byte VideoCard
    .4byte s114
    .4byte s115
    .4byte s116
    .4byte s117
    .4byte s118
    .4byte s119
    .4byte s120
    .4byte s121
    .4byte ParaFlipping
    .4byte DoxFlipping
    .4byte MediumRubble
    .4byte SmallRubble
    .4byte BigRubble
    .4byte DoxWithMokuba
    .4byte s128
    .4byte BigFive
    .4byte Teddy
    .4byte s131
    .4byte s132
    .4byte s133
    .4byte s134
    .4byte s135
    .4byte s136
    .4byte s137
    .4byte s138
    .4byte Odion
    .4byte FGD_Body
    .4byte FGD_Middle_Head
    .4byte FGD_Tail
    .4byte Fgd_Right_Heads
    .4byte Fgd_Left_Heads
    .4byte s145
    .4byte s146
    .4byte s147
    .4byte s148
    .4byte Butterfly
    .4byte s150
    .4byte s151
    .4byte YugiWithMillenniumPuzzle
    .global gMapTilesets
gMapTilesets:
    .incbin "baserom.gba", 0xE119F4, 0xF4
    .global gLowLayerTilemaps
gLowLayerTilemaps:
    .incbin "baserom.gba", 0xE11AE8, 0xF4
    .global gHighLayerTilemaps
gHighLayerTilemaps:
    .incbin "baserom.gba", 0xE11BDC, 0xF4
    .global gMapPaletteTable
gMapPaletteTable:
    .incbin "baserom.gba", 0xE11CD0, 0xF4
    .global gMapCollisions
gMapCollisions:
    .incbin "baserom.gba", 0xE11DC4, 0xF4





    .global gCardArts //card arts
gCardArts:
    .4byte gDataBlock_1837
    .4byte gDataBlock_0237
    .4byte gDataBlock_0238
    .4byte gDataBlock_0239
    .4byte gDataBlock_0240
    .4byte gDataBlock_0241
    .4byte gDataBlock_0242
    .4byte gDataBlock_0243
    .4byte gDataBlock_0244
    .4byte gDataBlock_0245
    .4byte gDataBlock_0246
    .4byte gDataBlock_0247
    .4byte gDataBlock_0248
    .4byte gDataBlock_0249
    .4byte gDataBlock_0250
    .4byte gDataBlock_0251
    .4byte gDataBlock_0252
    .4byte gDataBlock_0253
    .4byte gDataBlock_0254
    .4byte gDataBlock_0255
    .4byte gDataBlock_0256
    .4byte gDataBlock_0257
    .4byte gDataBlock_0258
    .4byte gDataBlock_0259
    .4byte gDataBlock_0260
    .4byte gDataBlock_0261
    .4byte gDataBlock_0262
    .4byte gDataBlock_0263
    .4byte gDataBlock_0264
    .4byte gDataBlock_0265
    .4byte gDataBlock_0266
    .4byte gDataBlock_0267
    .4byte gDataBlock_0268
    .4byte gDataBlock_0269
    .4byte gDataBlock_0270
    .4byte gDataBlock_0271
    .4byte gDataBlock_0272
    .4byte gDataBlock_0273
    .4byte gDataBlock_0274
    .4byte gDataBlock_0275
    .4byte gDataBlock_0276
    .4byte gDataBlock_0277
    .4byte gDataBlock_0278
    .4byte gDataBlock_0279
    .4byte gDataBlock_0280
    .4byte gDataBlock_0281
    .4byte gDataBlock_0282
    .4byte gDataBlock_0283
    .4byte gDataBlock_0284
    .4byte gDataBlock_0285
    .4byte gDataBlock_0286
    .4byte gDataBlock_0287
    .4byte gDataBlock_0288
    .4byte gDataBlock_0289
    .4byte gDataBlock_0290
    .4byte gDataBlock_0291
    .4byte gDataBlock_0292
    .4byte gDataBlock_0293
    .4byte gDataBlock_0294
    .4byte gDataBlock_0295
    .4byte gDataBlock_0296
    .4byte gDataBlock_0297
    .4byte gDataBlock_0298
    .4byte gDataBlock_0299
    .4byte gDataBlock_0300
    .4byte gDataBlock_0301
    .4byte gDataBlock_0302
    .4byte gDataBlock_0303
    .4byte gDataBlock_0304
    .4byte gDataBlock_0305
    .4byte gDataBlock_0306
    .4byte gDataBlock_0307
    .4byte gDataBlock_0308
    .4byte gDataBlock_0309
    .4byte gDataBlock_0310
    .4byte gDataBlock_0311
    .4byte gDataBlock_0312
    .4byte gDataBlock_0313
    .4byte gDataBlock_0314
    .4byte gDataBlock_0315
    .4byte gDataBlock_0316
    .4byte gDataBlock_0317
    .4byte gDataBlock_0318
    .4byte gDataBlock_0319
    .4byte gDataBlock_0320
    .4byte gDataBlock_0321
    .4byte gDataBlock_0322
    .4byte gDataBlock_0323
    .4byte gDataBlock_0324
    .4byte gDataBlock_0325
    .4byte gDataBlock_0326
    .4byte gDataBlock_0327
    .4byte gDataBlock_0328
    .4byte gDataBlock_0329
    .4byte gDataBlock_0330
    .4byte gDataBlock_0331
    .4byte gDataBlock_0332
    .4byte gDataBlock_0333
    .4byte gDataBlock_0334
    .4byte gDataBlock_0335
    .4byte gDataBlock_0336
    .4byte gDataBlock_0337
    .4byte gDataBlock_0338
    .4byte gDataBlock_0339
    .4byte gDataBlock_0340
    .4byte gDataBlock_0341
    .4byte gDataBlock_0342
    .4byte gDataBlock_0343
    .4byte gDataBlock_0344
    .4byte gDataBlock_0345
    .4byte gDataBlock_0346
    .4byte gDataBlock_0347
    .4byte gDataBlock_0348
    .4byte gDataBlock_0349
    .4byte gDataBlock_0350
    .4byte gDataBlock_0351
    .4byte gDataBlock_0352
    .4byte gDataBlock_0353
    .4byte gDataBlock_0354
    .4byte gDataBlock_0355
    .4byte gDataBlock_0356
    .4byte gDataBlock_0357
    .4byte gDataBlock_0358
    .4byte gDataBlock_0359
    .4byte gDataBlock_0360
    .4byte gDataBlock_0361
    .4byte gDataBlock_0362
    .4byte gDataBlock_0363
    .4byte gDataBlock_0364
    .4byte gDataBlock_0365
    .4byte gDataBlock_0366
    .4byte gDataBlock_0367
    .4byte gDataBlock_0368
    .4byte gDataBlock_0369
    .4byte gDataBlock_0370
    .4byte gDataBlock_0371
    .4byte gDataBlock_0372
    .4byte gDataBlock_0373
    .4byte gDataBlock_0374
    .4byte gDataBlock_0375
    .4byte gDataBlock_0376
    .4byte gDataBlock_0377
    .4byte gDataBlock_0378
    .4byte gDataBlock_0379
    .4byte gDataBlock_0380
    .4byte gDataBlock_0381
    .4byte gDataBlock_0382
    .4byte gDataBlock_0383
    .4byte gDataBlock_0384
    .4byte gDataBlock_0385
    .4byte gDataBlock_0386
    .4byte gDataBlock_0387
    .4byte gDataBlock_0388
    .4byte gDataBlock_0389
    .4byte gDataBlock_0390
    .4byte gDataBlock_0391
    .4byte gDataBlock_0392
    .4byte gDataBlock_0393
    .4byte gDataBlock_0394
    .4byte gDataBlock_0395
    .4byte gDataBlock_0396
    .4byte gDataBlock_0397
    .4byte gDataBlock_0398
    .4byte gDataBlock_0399
    .4byte gDataBlock_0400
    .4byte gDataBlock_0401
    .4byte gDataBlock_0402
    .4byte gDataBlock_0403
    .4byte gDataBlock_0404
    .4byte gDataBlock_0405
    .4byte gDataBlock_0406
    .4byte gDataBlock_0407
    .4byte gDataBlock_0408
    .4byte gDataBlock_0409
    .4byte gDataBlock_0410
    .4byte gDataBlock_0411
    .4byte gDataBlock_0412
    .4byte gDataBlock_0413
    .4byte gDataBlock_0414
    .4byte gDataBlock_0415
    .4byte gDataBlock_0416
    .4byte gDataBlock_0417
    .4byte gDataBlock_0418
    .4byte gDataBlock_0419
    .4byte gDataBlock_0420
    .4byte gDataBlock_0421
    .4byte gDataBlock_0422
    .4byte gDataBlock_0423
    .4byte gDataBlock_0424
    .4byte gDataBlock_0425
    .4byte gDataBlock_0426
    .4byte gDataBlock_0427
    .4byte gDataBlock_0428
    .4byte gDataBlock_0429
    .4byte gDataBlock_0430
    .4byte gDataBlock_0431
    .4byte gDataBlock_0432
    .4byte gDataBlock_0433
    .4byte gDataBlock_0434
    .4byte gDataBlock_0435
    .4byte gDataBlock_0436
    .4byte gDataBlock_0437
    .4byte gDataBlock_0438
    .4byte gDataBlock_0439
    .4byte gDataBlock_0440
    .4byte gDataBlock_0441
    .4byte gDataBlock_0442
    .4byte gDataBlock_0443
    .4byte gDataBlock_0444
    .4byte gDataBlock_0445
    .4byte gDataBlock_0446
    .4byte gDataBlock_0447
    .4byte gDataBlock_0448
    .4byte gDataBlock_0449
    .4byte gDataBlock_0450
    .4byte gDataBlock_0451
    .4byte gDataBlock_0452
    .4byte gDataBlock_0453
    .4byte gDataBlock_0454
    .4byte gDataBlock_0455
    .4byte gDataBlock_0456
    .4byte gDataBlock_0457
    .4byte gDataBlock_0458
    .4byte gDataBlock_0459
    .4byte gDataBlock_0460
    .4byte gDataBlock_0461
    .4byte gDataBlock_0462
    .4byte gDataBlock_0463
    .4byte gDataBlock_0464
    .4byte gDataBlock_0465
    .4byte gDataBlock_0466
    .4byte gDataBlock_0467
    .4byte gDataBlock_0468
    .4byte gDataBlock_0469
    .4byte gDataBlock_0470
    .4byte gDataBlock_0471
    .4byte gDataBlock_0472
    .4byte gDataBlock_0473
    .4byte gDataBlock_0474
    .4byte gDataBlock_0475
    .4byte gDataBlock_0476
    .4byte gDataBlock_0477
    .4byte gDataBlock_0478
    .4byte gDataBlock_0479
    .4byte gDataBlock_0480
    .4byte gDataBlock_0481
    .4byte gDataBlock_0482
    .4byte gDataBlock_0483
    .4byte gDataBlock_0484
    .4byte gDataBlock_0485
    .4byte gDataBlock_0486
    .4byte gDataBlock_0487
    .4byte gDataBlock_0488
    .4byte gDataBlock_0489
    .4byte gDataBlock_0490
    .4byte gDataBlock_0491
    .4byte gDataBlock_0492
    .4byte gDataBlock_0493
    .4byte gDataBlock_0494
    .4byte gDataBlock_0495
    .4byte gDataBlock_0496
    .4byte gDataBlock_0497
    .4byte gDataBlock_0498
    .4byte gDataBlock_0499
    .4byte gDataBlock_0500
    .4byte gDataBlock_0501
    .4byte gDataBlock_0502
    .4byte gDataBlock_0503
    .4byte gDataBlock_0504
    .4byte gDataBlock_0505
    .4byte gDataBlock_0506
    .4byte gDataBlock_0507
    .4byte gDataBlock_0508
    .4byte gDataBlock_0509
    .4byte gDataBlock_0510
    .4byte gDataBlock_0511
    .4byte gDataBlock_0512
    .4byte gDataBlock_0513
    .4byte gDataBlock_0514
    .4byte gDataBlock_0515
    .4byte gDataBlock_0516
    .4byte gDataBlock_0517
    .4byte gDataBlock_0518
    .4byte gDataBlock_0519
    .4byte gDataBlock_0520
    .4byte gDataBlock_0521
    .4byte gDataBlock_0522
    .4byte gDataBlock_0523
    .4byte gDataBlock_0524
    .4byte gDataBlock_0525
    .4byte gDataBlock_0526
    .4byte gDataBlock_0527
    .4byte gDataBlock_0528
    .4byte gDataBlock_0529
    .4byte gDataBlock_0530
    .4byte gDataBlock_0531
    .4byte gDataBlock_0532
    .4byte gDataBlock_0533
    .4byte gDataBlock_0534
    .4byte gDataBlock_0535
    .4byte gDataBlock_0536
    .4byte gDataBlock_0537
    .4byte gDataBlock_0538
    .4byte gDataBlock_0539
    .4byte gDataBlock_0540
    .4byte gDataBlock_0541
    .4byte gDataBlock_0542
    .4byte gDataBlock_0543
    .4byte gDataBlock_0544
    .4byte gDataBlock_0545
    .4byte gDataBlock_0546
    .4byte gDataBlock_0547
    .4byte gDataBlock_0548
    .4byte gDataBlock_0549
    .4byte gDataBlock_0550
    .4byte gDataBlock_0551
    .4byte gDataBlock_0552
    .4byte gDataBlock_0553
    .4byte gDataBlock_0554
    .4byte gDataBlock_0555
    .4byte gDataBlock_0556
    .4byte gDataBlock_0557
    .4byte gDataBlock_0558
    .4byte gDataBlock_0559
    .4byte gDataBlock_0560
    .4byte gDataBlock_0561
    .4byte gDataBlock_0562
    .4byte gDataBlock_0563
    .4byte gDataBlock_0564
    .4byte gDataBlock_0565
    .4byte gDataBlock_0566
    .4byte gDataBlock_0567
    .4byte gDataBlock_0568
    .4byte gDataBlock_0569
    .4byte gDataBlock_0570
    .4byte gDataBlock_0571
    .4byte gDataBlock_0572
    .4byte gDataBlock_0573
    .4byte gDataBlock_0574
    .4byte gDataBlock_0575
    .4byte gDataBlock_0576
    .4byte gDataBlock_0577
    .4byte gDataBlock_0578
    .4byte gDataBlock_0579
    .4byte gDataBlock_0580
    .4byte gDataBlock_0581
    .4byte gDataBlock_0582
    .4byte gDataBlock_0583
    .4byte gDataBlock_0584
    .4byte gDataBlock_0585
    .4byte gDataBlock_0586
    .4byte gDataBlock_0587
    .4byte gDataBlock_0588
    .4byte gDataBlock_0589
    .4byte gDataBlock_0590
    .4byte gDataBlock_0591
    .4byte gDataBlock_0592
    .4byte gDataBlock_0593
    .4byte gDataBlock_0594
    .4byte gDataBlock_0595
    .4byte gDataBlock_0596
    .4byte gDataBlock_0597
    .4byte gDataBlock_0598
    .4byte gDataBlock_0599
    .4byte gDataBlock_0600
    .4byte gDataBlock_0601
    .4byte gDataBlock_0602
    .4byte gDataBlock_0603
    .4byte gDataBlock_0604
    .4byte gDataBlock_0605
    .4byte gDataBlock_0606
    .4byte gDataBlock_0607
    .4byte gDataBlock_0608
    .4byte gDataBlock_0609
    .4byte gDataBlock_0610
    .4byte gDataBlock_0611
    .4byte gDataBlock_0612
    .4byte gDataBlock_0613
    .4byte gDataBlock_0614
    .4byte gDataBlock_0615
    .4byte gDataBlock_0616
    .4byte gDataBlock_0617
    .4byte gDataBlock_0618
    .4byte gDataBlock_0619
    .4byte gDataBlock_0620
    .4byte gDataBlock_0621
    .4byte gDataBlock_0622
    .4byte gDataBlock_0623
    .4byte gDataBlock_0624
    .4byte gDataBlock_0625
    .4byte gDataBlock_0626
    .4byte gDataBlock_0627
    .4byte gDataBlock_0628
    .4byte gDataBlock_0629
    .4byte gDataBlock_0630
    .4byte gDataBlock_0631
    .4byte gDataBlock_0632
    .4byte gDataBlock_0633
    .4byte gDataBlock_0634
    .4byte gDataBlock_0635
    .4byte gDataBlock_0636
    .4byte gDataBlock_0637
    .4byte gDataBlock_0638
    .4byte gDataBlock_0639
    .4byte gDataBlock_0640
    .4byte gDataBlock_0641
    .4byte gDataBlock_0642
    .4byte gDataBlock_0643
    .4byte gDataBlock_0644
    .4byte gDataBlock_0645
    .4byte gDataBlock_0646
    .4byte gDataBlock_0647
    .4byte gDataBlock_0648
    .4byte gDataBlock_0649
    .4byte gDataBlock_0650
    .4byte gDataBlock_0651
    .4byte gDataBlock_0652
    .4byte gDataBlock_0653
    .4byte gDataBlock_0654
    .4byte gDataBlock_0655
    .4byte gDataBlock_0656
    .4byte gDataBlock_0657
    .4byte gDataBlock_0658
    .4byte gDataBlock_0659
    .4byte gDataBlock_0660
    .4byte gDataBlock_0661
    .4byte gDataBlock_0662
    .4byte gDataBlock_0663
    .4byte gDataBlock_0664
    .4byte gDataBlock_0665
    .4byte gDataBlock_0666
    .4byte gDataBlock_0667
    .4byte gDataBlock_0668
    .4byte gDataBlock_0669
    .4byte gDataBlock_0670
    .4byte gDataBlock_0671
    .4byte gDataBlock_0672
    .4byte gDataBlock_0673
    .4byte gDataBlock_0674
    .4byte gDataBlock_0675
    .4byte gDataBlock_0676
    .4byte gDataBlock_0677
    .4byte gDataBlock_0678
    .4byte gDataBlock_0679
    .4byte gDataBlock_0680
    .4byte gDataBlock_0681
    .4byte gDataBlock_0682
    .4byte gDataBlock_0683
    .4byte gDataBlock_0684
    .4byte gDataBlock_0685
    .4byte gDataBlock_0686
    .4byte gDataBlock_0687
    .4byte gDataBlock_0688
    .4byte gDataBlock_0689
    .4byte gDataBlock_0690
    .4byte gDataBlock_0691
    .4byte gDataBlock_0692
    .4byte gDataBlock_0693
    .4byte gDataBlock_0694
    .4byte gDataBlock_0695
    .4byte gDataBlock_0696
    .4byte gDataBlock_0697
    .4byte gDataBlock_0698
    .4byte gDataBlock_0699
    .4byte gDataBlock_0700
    .4byte gDataBlock_0701
    .4byte gDataBlock_0702
    .4byte gDataBlock_0703
    .4byte gDataBlock_0704
    .4byte gDataBlock_0705
    .4byte gDataBlock_0706
    .4byte gDataBlock_0707
    .4byte gDataBlock_0708
    .4byte gDataBlock_0709
    .4byte gDataBlock_0710
    .4byte gDataBlock_0711
    .4byte gDataBlock_0712
    .4byte gDataBlock_0713
    .4byte gDataBlock_0714
    .4byte gDataBlock_0715
    .4byte gDataBlock_0716
    .4byte gDataBlock_0717
    .4byte gDataBlock_0718
    .4byte gDataBlock_0719
    .4byte gDataBlock_0720
    .4byte gDataBlock_0721
    .4byte gDataBlock_0722
    .4byte gDataBlock_0723
    .4byte gDataBlock_0724
    .4byte gDataBlock_0725
    .4byte gDataBlock_0726
    .4byte gDataBlock_0727
    .4byte gDataBlock_0728
    .4byte gDataBlock_0729
    .4byte gDataBlock_0730
    .4byte gDataBlock_0731
    .4byte gDataBlock_0732
    .4byte gDataBlock_0733
    .4byte gDataBlock_0734
    .4byte gDataBlock_0735
    .4byte gDataBlock_0736
    .4byte gDataBlock_0737
    .4byte gDataBlock_0738
    .4byte gDataBlock_0739
    .4byte gDataBlock_0740
    .4byte gDataBlock_0741
    .4byte gDataBlock_0742
    .4byte gDataBlock_0743
    .4byte gDataBlock_0744
    .4byte gDataBlock_0745
    .4byte gDataBlock_0746
    .4byte gDataBlock_0747
    .4byte gDataBlock_0748
    .4byte gDataBlock_0749
    .4byte gDataBlock_0750
    .4byte gDataBlock_0751
    .4byte gDataBlock_0752
    .4byte gDataBlock_0753
    .4byte gDataBlock_0754
    .4byte gDataBlock_0755
    .4byte gDataBlock_0756
    .4byte gDataBlock_0757
    .4byte gDataBlock_0758
    .4byte gDataBlock_0759
    .4byte gDataBlock_0760
    .4byte gDataBlock_0761
    .4byte gDataBlock_0762
    .4byte gDataBlock_0763
    .4byte gDataBlock_0764
    .4byte gDataBlock_0765
    .4byte gDataBlock_0766
    .4byte gDataBlock_0767
    .4byte gDataBlock_0768
    .4byte gDataBlock_0769
    .4byte gDataBlock_0770
    .4byte gDataBlock_0771
    .4byte gDataBlock_0772
    .4byte gDataBlock_0773
    .4byte gDataBlock_0774
    .4byte gDataBlock_0775
    .4byte gDataBlock_0776
    .4byte gDataBlock_0777
    .4byte gDataBlock_0778
    .4byte gDataBlock_0779
    .4byte gDataBlock_0780
    .4byte gDataBlock_0781
    .4byte gDataBlock_0782
    .4byte gDataBlock_0783
    .4byte gDataBlock_0784
    .4byte gDataBlock_0785
    .4byte gDataBlock_0786
    .4byte gDataBlock_0787
    .4byte gDataBlock_0788
    .4byte gDataBlock_0789
    .4byte gDataBlock_0790
    .4byte gDataBlock_0791
    .4byte gDataBlock_0792
    .4byte gDataBlock_0793
    .4byte gDataBlock_0794
    .4byte gDataBlock_0795
    .4byte gDataBlock_0796
    .4byte gDataBlock_0797
    .4byte gDataBlock_0798
    .4byte gDataBlock_0799
    .4byte gDataBlock_0800
    .4byte gDataBlock_0801
    .4byte gDataBlock_0802
    .4byte gDataBlock_0803
    .4byte gDataBlock_0804
    .4byte gDataBlock_0805
    .4byte gDataBlock_0806
    .4byte gDataBlock_0807
    .4byte gDataBlock_0808
    .4byte gDataBlock_0809
    .4byte gDataBlock_0810
    .4byte gDataBlock_0811
    .4byte gDataBlock_0812
    .4byte gDataBlock_0813
    .4byte gDataBlock_0814
    .4byte gDataBlock_0815
    .4byte gDataBlock_0816
    .4byte gDataBlock_0817
    .4byte gDataBlock_0818
    .4byte gDataBlock_0819
    .4byte gDataBlock_0820
    .4byte gDataBlock_0821
    .4byte gDataBlock_0822
    .4byte gDataBlock_0823
    .4byte gDataBlock_0824
    .4byte gDataBlock_0825
    .4byte gDataBlock_0826
    .4byte gDataBlock_0827
    .4byte gDataBlock_0828
    .4byte gDataBlock_0829
    .4byte gDataBlock_0830
    .4byte gDataBlock_0831
    .4byte gDataBlock_0832
    .4byte gDataBlock_0833
    .4byte gDataBlock_0834
    .4byte gDataBlock_0835
    .4byte gDataBlock_0836
    .4byte gDataBlock_0837
    .4byte gDataBlock_0838
    .4byte gDataBlock_0839
    .4byte gDataBlock_0840
    .4byte gDataBlock_0841
    .4byte gDataBlock_0842
    .4byte gDataBlock_0843
    .4byte gDataBlock_0844
    .4byte gDataBlock_0845
    .4byte gDataBlock_0846
    .4byte gDataBlock_0847
    .4byte gDataBlock_0848
    .4byte gDataBlock_0849
    .4byte gDataBlock_0850
    .4byte gDataBlock_0851
    .4byte gDataBlock_0852
    .4byte gDataBlock_0853
    .4byte gDataBlock_0854
    .4byte gDataBlock_0855
    .4byte gDataBlock_0856
    .4byte gDataBlock_0857
    .4byte gDataBlock_0858
    .4byte gDataBlock_0859
    .4byte gDataBlock_0860
    .4byte gDataBlock_0861
    .4byte gDataBlock_0862
    .4byte gDataBlock_0863
    .4byte gDataBlock_0864
    .4byte gDataBlock_0865
    .4byte gDataBlock_0866
    .4byte gDataBlock_0867
    .4byte gDataBlock_0868
    .4byte gDataBlock_0869
    .4byte gDataBlock_0870
    .4byte gDataBlock_0871
    .4byte gDataBlock_0872
    .4byte gDataBlock_0873
    .4byte gDataBlock_0874
    .4byte gDataBlock_0875
    .4byte gDataBlock_0876
    .4byte gDataBlock_0877
    .4byte gDataBlock_0878
    .4byte gDataBlock_0879
    .4byte gDataBlock_0880
    .4byte gDataBlock_0881
    .4byte gDataBlock_0882
    .4byte gDataBlock_0883
    .4byte gDataBlock_0884
    .4byte gDataBlock_0885
    .4byte gDataBlock_0886
    .4byte gDataBlock_0887
    .4byte gDataBlock_0888
    .4byte gDataBlock_0889
    .4byte gDataBlock_0890
    .4byte gDataBlock_0891
    .4byte gDataBlock_0892
    .4byte gDataBlock_0893
    .4byte gDataBlock_0894
    .4byte gDataBlock_0895
    .4byte gDataBlock_0896
    .4byte gDataBlock_0897
    .4byte gDataBlock_0898
    .4byte gDataBlock_0899
    .4byte gDataBlock_0900
    .4byte gDataBlock_0901
    .4byte gDataBlock_0902
    .4byte gDataBlock_0903
    .4byte gDataBlock_0904
    .4byte gDataBlock_0905
    .4byte gDataBlock_0906
    .4byte gDataBlock_0907
    .4byte gDataBlock_0908
    .4byte gDataBlock_0909
    .4byte gDataBlock_0910
    .4byte gDataBlock_0911
    .4byte gDataBlock_0912
    .4byte gDataBlock_0913
    .4byte gDataBlock_0914
    .4byte gDataBlock_0915
    .4byte gDataBlock_0916
    .4byte gDataBlock_0917
    .4byte gDataBlock_0918
    .4byte gDataBlock_0919
    .4byte gDataBlock_0920
    .4byte gDataBlock_0921
    .4byte gDataBlock_0922
    .4byte gDataBlock_0923
    .4byte gDataBlock_0924
    .4byte gDataBlock_0925
    .4byte gDataBlock_0926
    .4byte gDataBlock_0927
    .4byte gDataBlock_0928
    .4byte gDataBlock_0929
    .4byte gDataBlock_0930
    .4byte gDataBlock_0931
    .4byte gDataBlock_0932
    .4byte gDataBlock_0933
    .4byte gDataBlock_0934
    .4byte gDataBlock_0935
    .4byte gDataBlock_0936
    .4byte gDataBlock_0937
    .4byte gDataBlock_0938
    .4byte gDataBlock_0939
    .4byte gDataBlock_0940
    .4byte gDataBlock_0941
    .4byte gDataBlock_0942
    .4byte gDataBlock_0943
    .4byte gDataBlock_0944
    .4byte gDataBlock_0945
    .4byte gDataBlock_0946
    .4byte gDataBlock_0947
    .4byte gDataBlock_0948
    .4byte gDataBlock_0949
    .4byte gDataBlock_0950
    .4byte gDataBlock_0951
    .4byte gDataBlock_0952
    .4byte gDataBlock_0953
    .4byte gDataBlock_0954
    .4byte gDataBlock_0955
    .4byte gDataBlock_0956
    .4byte gDataBlock_0957
    .4byte gDataBlock_0958
    .4byte gDataBlock_0959
    .4byte gDataBlock_0960
    .4byte gDataBlock_0961
    .4byte gDataBlock_0962
    .4byte gDataBlock_0963
    .4byte gDataBlock_0964
    .4byte gDataBlock_0965
    .4byte gDataBlock_0966
    .4byte gDataBlock_0967
    .4byte gDataBlock_0968
    .4byte gDataBlock_0969
    .4byte gDataBlock_0970
    .4byte gDataBlock_0971
    .4byte gDataBlock_0972
    .4byte gDataBlock_0973
    .4byte gDataBlock_0974
    .4byte gDataBlock_0975
    .4byte gDataBlock_0976
    .4byte gDataBlock_0977
    .4byte gDataBlock_0978
    .4byte gDataBlock_0979
    .4byte gDataBlock_0980
    .4byte gDataBlock_0981
    .4byte gDataBlock_0982
    .4byte gDataBlock_0983
    .4byte gDataBlock_0984
    .4byte gDataBlock_0985
    .4byte gDataBlock_0986
    .4byte gDataBlock_0987
    .4byte gDataBlock_0988
    .4byte gDataBlock_0989
    .4byte gDataBlock_0990
    .4byte gDataBlock_0991
    .4byte gDataBlock_0992
    .4byte gDataBlock_0993
    .4byte gDataBlock_0994
    .4byte gDataBlock_0995
    .4byte gDataBlock_0996
    .4byte gDataBlock_0997
    .4byte gDataBlock_0998
    .4byte gDataBlock_0999
    .4byte gDataBlock_1000
    .4byte gDataBlock_1001
    .4byte gDataBlock_1002
    .4byte gDataBlock_1003
    .4byte gDataBlock_1004
    .4byte gDataBlock_1005
    .4byte gDataBlock_1006
    .4byte gDataBlock_1007
    .4byte gDataBlock_1008
    .4byte gDataBlock_1009
    .4byte gDataBlock_1010
    .4byte gDataBlock_1011
    .4byte gDataBlock_1012
    .4byte gDataBlock_1013
    .4byte gDataBlock_1014
    .4byte gDataBlock_1015
    .4byte gDataBlock_1016
    .4byte gDataBlock_1017
    .4byte gDataBlock_1018
    .4byte gDataBlock_1019
    .4byte gDataBlock_1020
    .4byte gDataBlock_1021
    .4byte gDataBlock_1022
    .4byte gDataBlock_1023
    .4byte gDataBlock_1024
    .4byte gDataBlock_1025
    .4byte gDataBlock_1026
    .4byte gDataBlock_1027
    .4byte gDataBlock_1028
    .4byte gDataBlock_1029
    .4byte gDataBlock_1030
    .4byte gDataBlock_1031
    .4byte gDataBlock_1032
    .4byte gDataBlock_1033
    .4byte gDataBlock_1034
    .4byte gDataBlock_1035
    .4byte gDataBlock_1036

    .global gCardArtPalettes @card art palettes
gCardArtPalettes:
    .4byte gDataBlock_1838
    .4byte gDataBlock_1037
    .4byte gDataBlock_1038
    .4byte gDataBlock_1039
    .4byte gDataBlock_1040
    .4byte gDataBlock_1041
    .4byte gDataBlock_1042
    .4byte gDataBlock_1043
    .4byte gDataBlock_1044
    .4byte gDataBlock_1045
    .4byte gDataBlock_1046
    .4byte gDataBlock_1047
    .4byte gDataBlock_1048
    .4byte gDataBlock_1049
    .4byte gDataBlock_1050
    .4byte gDataBlock_1051
    .4byte gDataBlock_1052
    .4byte gDataBlock_1053
    .4byte gDataBlock_1054
    .4byte gDataBlock_1055
    .4byte gDataBlock_1056
    .4byte gDataBlock_1057
    .4byte gDataBlock_1058
    .4byte gDataBlock_1059
    .4byte gDataBlock_1060
    .4byte gDataBlock_1061
    .4byte gDataBlock_1062
    .4byte gDataBlock_1063
    .4byte gDataBlock_1064
    .4byte gDataBlock_1065
    .4byte gDataBlock_1066
    .4byte gDataBlock_1067
    .4byte gDataBlock_1068
    .4byte gDataBlock_1069
    .4byte gDataBlock_1070
    .4byte gDataBlock_1071
    .4byte gDataBlock_1072
    .4byte gDataBlock_1073
    .4byte gDataBlock_1074
    .4byte gDataBlock_1075
    .4byte gDataBlock_1076
    .4byte gDataBlock_1077
    .4byte gDataBlock_1078
    .4byte gDataBlock_1079
    .4byte gDataBlock_1080
    .4byte gDataBlock_1081
    .4byte gDataBlock_1082
    .4byte gDataBlock_1083
    .4byte gDataBlock_1084
    .4byte gDataBlock_1085
    .4byte gDataBlock_1086
    .4byte gDataBlock_1087
    .4byte gDataBlock_1088
    .4byte gDataBlock_1089
    .4byte gDataBlock_1090
    .4byte gDataBlock_1091
    .4byte gDataBlock_1092
    .4byte gDataBlock_1093
    .4byte gDataBlock_1094
    .4byte gDataBlock_1095
    .4byte gDataBlock_1096
    .4byte gDataBlock_1097
    .4byte gDataBlock_1098
    .4byte gDataBlock_1099
    .4byte gDataBlock_1100
    .4byte gDataBlock_1101
    .4byte gDataBlock_1102
    .4byte gDataBlock_1103
    .4byte gDataBlock_1104
    .4byte gDataBlock_1105
    .4byte gDataBlock_1106
    .4byte gDataBlock_1107
    .4byte gDataBlock_1108
    .4byte gDataBlock_1109
    .4byte gDataBlock_1110
    .4byte gDataBlock_1111
    .4byte gDataBlock_1112
    .4byte gDataBlock_1113
    .4byte gDataBlock_1114
    .4byte gDataBlock_1115
    .4byte gDataBlock_1116
    .4byte gDataBlock_1117
    .4byte gDataBlock_1118
    .4byte gDataBlock_1119
    .4byte gDataBlock_1120
    .4byte gDataBlock_1121
    .4byte gDataBlock_1122
    .4byte gDataBlock_1123
    .4byte gDataBlock_1124
    .4byte gDataBlock_1125
    .4byte gDataBlock_1126
    .4byte gDataBlock_1127
    .4byte gDataBlock_1128
    .4byte gDataBlock_1129
    .4byte gDataBlock_1130
    .4byte gDataBlock_1131
    .4byte gDataBlock_1132
    .4byte gDataBlock_1133
    .4byte gDataBlock_1134
    .4byte gDataBlock_1135
    .4byte gDataBlock_1136
    .4byte gDataBlock_1137
    .4byte gDataBlock_1138
    .4byte gDataBlock_1139
    .4byte gDataBlock_1140
    .4byte gDataBlock_1141
    .4byte gDataBlock_1142
    .4byte gDataBlock_1143
    .4byte gDataBlock_1144
    .4byte gDataBlock_1145
    .4byte gDataBlock_1146
    .4byte gDataBlock_1147
    .4byte gDataBlock_1148
    .4byte gDataBlock_1149
    .4byte gDataBlock_1150
    .4byte gDataBlock_1151
    .4byte gDataBlock_1152
    .4byte gDataBlock_1153
    .4byte gDataBlock_1154
    .4byte gDataBlock_1155
    .4byte gDataBlock_1156
    .4byte gDataBlock_1157
    .4byte gDataBlock_1158
    .4byte gDataBlock_1159
    .4byte gDataBlock_1160
    .4byte gDataBlock_1161
    .4byte gDataBlock_1162
    .4byte gDataBlock_1163
    .4byte gDataBlock_1164
    .4byte gDataBlock_1165
    .4byte gDataBlock_1166
    .4byte gDataBlock_1167
    .4byte gDataBlock_1168
    .4byte gDataBlock_1169
    .4byte gDataBlock_1170
    .4byte gDataBlock_1171
    .4byte gDataBlock_1172
    .4byte gDataBlock_1173
    .4byte gDataBlock_1174
    .4byte gDataBlock_1175
    .4byte gDataBlock_1176
    .4byte gDataBlock_1177
    .4byte gDataBlock_1178
    .4byte gDataBlock_1179
    .4byte gDataBlock_1180
    .4byte gDataBlock_1181
    .4byte gDataBlock_1182
    .4byte gDataBlock_1183
    .4byte gDataBlock_1184
    .4byte gDataBlock_1185
    .4byte gDataBlock_1186
    .4byte gDataBlock_1187
    .4byte gDataBlock_1188
    .4byte gDataBlock_1189
    .4byte gDataBlock_1190
    .4byte gDataBlock_1191
    .4byte gDataBlock_1192
    .4byte gDataBlock_1193
    .4byte gDataBlock_1194
    .4byte gDataBlock_1195
    .4byte gDataBlock_1196
    .4byte gDataBlock_1197
    .4byte gDataBlock_1198
    .4byte gDataBlock_1199
    .4byte gDataBlock_1200
    .4byte gDataBlock_1201
    .4byte gDataBlock_1202
    .4byte gDataBlock_1203
    .4byte gDataBlock_1204
    .4byte gDataBlock_1205
    .4byte gDataBlock_1206
    .4byte gDataBlock_1207
    .4byte gDataBlock_1208
    .4byte gDataBlock_1209
    .4byte gDataBlock_1210
    .4byte gDataBlock_1211
    .4byte gDataBlock_1212
    .4byte gDataBlock_1213
    .4byte gDataBlock_1214
    .4byte gDataBlock_1215
    .4byte gDataBlock_1216
    .4byte gDataBlock_1217
    .4byte gDataBlock_1218
    .4byte gDataBlock_1219
    .4byte gDataBlock_1220
    .4byte gDataBlock_1221
    .4byte gDataBlock_1222
    .4byte gDataBlock_1223
    .4byte gDataBlock_1224
    .4byte gDataBlock_1225
    .4byte gDataBlock_1226
    .4byte gDataBlock_1227
    .4byte gDataBlock_1228
    .4byte gDataBlock_1229
    .4byte gDataBlock_1230
    .4byte gDataBlock_1231
    .4byte gDataBlock_1232
    .4byte gDataBlock_1233
    .4byte gDataBlock_1234
    .4byte gDataBlock_1235
    .4byte gDataBlock_1236
    .4byte gDataBlock_1237
    .4byte gDataBlock_1238
    .4byte gDataBlock_1239
    .4byte gDataBlock_1240
    .4byte gDataBlock_1241
    .4byte gDataBlock_1242
    .4byte gDataBlock_1243
    .4byte gDataBlock_1244
    .4byte gDataBlock_1245
    .4byte gDataBlock_1246
    .4byte gDataBlock_1247
    .4byte gDataBlock_1248
    .4byte gDataBlock_1249
    .4byte gDataBlock_1250
    .4byte gDataBlock_1251
    .4byte gDataBlock_1252
    .4byte gDataBlock_1253
    .4byte gDataBlock_1254
    .4byte gDataBlock_1255
    .4byte gDataBlock_1256
    .4byte gDataBlock_1257
    .4byte gDataBlock_1258
    .4byte gDataBlock_1259
    .4byte gDataBlock_1260
    .4byte gDataBlock_1261
    .4byte gDataBlock_1262
    .4byte gDataBlock_1263
    .4byte gDataBlock_1264
    .4byte gDataBlock_1265
    .4byte gDataBlock_1266
    .4byte gDataBlock_1267
    .4byte gDataBlock_1268
    .4byte gDataBlock_1269
    .4byte gDataBlock_1270
    .4byte gDataBlock_1271
    .4byte gDataBlock_1272
    .4byte gDataBlock_1273
    .4byte gDataBlock_1274
    .4byte gDataBlock_1275
    .4byte gDataBlock_1276
    .4byte gDataBlock_1277
    .4byte gDataBlock_1278
    .4byte gDataBlock_1279
    .4byte gDataBlock_1280
    .4byte gDataBlock_1281
    .4byte gDataBlock_1282
    .4byte gDataBlock_1283
    .4byte gDataBlock_1284
    .4byte gDataBlock_1285
    .4byte gDataBlock_1286
    .4byte gDataBlock_1287
    .4byte gDataBlock_1288
    .4byte gDataBlock_1289
    .4byte gDataBlock_1290
    .4byte gDataBlock_1291
    .4byte gDataBlock_1292
    .4byte gDataBlock_1293
    .4byte gDataBlock_1294
    .4byte gDataBlock_1295
    .4byte gDataBlock_1296
    .4byte gDataBlock_1297
    .4byte gDataBlock_1298
    .4byte gDataBlock_1299
    .4byte gDataBlock_1300
    .4byte gDataBlock_1301
    .4byte gDataBlock_1302
    .4byte gDataBlock_1303
    .4byte gDataBlock_1304
    .4byte gDataBlock_1305
    .4byte gDataBlock_1306
    .4byte gDataBlock_1307
    .4byte gDataBlock_1308
    .4byte gDataBlock_1309
    .4byte gDataBlock_1310
    .4byte gDataBlock_1311
    .4byte gDataBlock_1312
    .4byte gDataBlock_1313
    .4byte gDataBlock_1314
    .4byte gDataBlock_1315
    .4byte gDataBlock_1316
    .4byte gDataBlock_1317
    .4byte gDataBlock_1318
    .4byte gDataBlock_1319
    .4byte gDataBlock_1320
    .4byte gDataBlock_1321
    .4byte gDataBlock_1322
    .4byte gDataBlock_1323
    .4byte gDataBlock_1324
    .4byte gDataBlock_1325
    .4byte gDataBlock_1326
    .4byte gDataBlock_1327
    .4byte gDataBlock_1328
    .4byte gDataBlock_1329
    .4byte gDataBlock_1330
    .4byte gDataBlock_1331
    .4byte gDataBlock_1332
    .4byte gDataBlock_1333
    .4byte gDataBlock_1334
    .4byte gDataBlock_1335
    .4byte gDataBlock_1336
    .4byte gDataBlock_1337
    .4byte gDataBlock_1338
    .4byte gDataBlock_1339
    .4byte gDataBlock_1340
    .4byte gDataBlock_1341
    .4byte gDataBlock_1342
    .4byte gDataBlock_1343
    .4byte gDataBlock_1344
    .4byte gDataBlock_1345
    .4byte gDataBlock_1346
    .4byte gDataBlock_1347
    .4byte gDataBlock_1348
    .4byte gDataBlock_1349
    .4byte gDataBlock_1350
    .4byte gDataBlock_1351
    .4byte gDataBlock_1352
    .4byte gDataBlock_1353
    .4byte gDataBlock_1354
    .4byte gDataBlock_1355
    .4byte gDataBlock_1356
    .4byte gDataBlock_1357
    .4byte gDataBlock_1358
    .4byte gDataBlock_1359
    .4byte gDataBlock_1360
    .4byte gDataBlock_1361
    .4byte gDataBlock_1362
    .4byte gDataBlock_1363
    .4byte gDataBlock_1364
    .4byte gDataBlock_1365
    .4byte gDataBlock_1366
    .4byte gDataBlock_1367
    .4byte gDataBlock_1368
    .4byte gDataBlock_1369
    .4byte gDataBlock_1370
    .4byte gDataBlock_1371
    .4byte gDataBlock_1372
    .4byte gDataBlock_1373
    .4byte gDataBlock_1374
    .4byte gDataBlock_1375
    .4byte gDataBlock_1376
    .4byte gDataBlock_1377
    .4byte gDataBlock_1378
    .4byte gDataBlock_1379
    .4byte gDataBlock_1380
    .4byte gDataBlock_1381
    .4byte gDataBlock_1382
    .4byte gDataBlock_1383
    .4byte gDataBlock_1384
    .4byte gDataBlock_1385
    .4byte gDataBlock_1386
    .4byte gDataBlock_1387
    .4byte gDataBlock_1388
    .4byte gDataBlock_1389
    .4byte gDataBlock_1390
    .4byte gDataBlock_1391
    .4byte gDataBlock_1392
    .4byte gDataBlock_1393
    .4byte gDataBlock_1394
    .4byte gDataBlock_1395
    .4byte gDataBlock_1396
    .4byte gDataBlock_1397
    .4byte gDataBlock_1398
    .4byte gDataBlock_1399
    .4byte gDataBlock_1400
    .4byte gDataBlock_1401
    .4byte gDataBlock_1402
    .4byte gDataBlock_1403
    .4byte gDataBlock_1404
    .4byte gDataBlock_1405
    .4byte gDataBlock_1406
    .4byte gDataBlock_1407
    .4byte gDataBlock_1408
    .4byte gDataBlock_1409
    .4byte gDataBlock_1410
    .4byte gDataBlock_1411
    .4byte gDataBlock_1412
    .4byte gDataBlock_1413
    .4byte gDataBlock_1414
    .4byte gDataBlock_1415
    .4byte gDataBlock_1416
    .4byte gDataBlock_1417
    .4byte gDataBlock_1418
    .4byte gDataBlock_1419
    .4byte gDataBlock_1420
    .4byte gDataBlock_1421
    .4byte gDataBlock_1422
    .4byte gDataBlock_1423
    .4byte gDataBlock_1424
    .4byte gDataBlock_1425
    .4byte gDataBlock_1426
    .4byte gDataBlock_1427
    .4byte gDataBlock_1428
    .4byte gDataBlock_1429
    .4byte gDataBlock_1430
    .4byte gDataBlock_1431
    .4byte gDataBlock_1432
    .4byte gDataBlock_1433
    .4byte gDataBlock_1434
    .4byte gDataBlock_1435
    .4byte gDataBlock_1436
    .4byte gDataBlock_1437
    .4byte gDataBlock_1438
    .4byte gDataBlock_1439
    .4byte gDataBlock_1440
    .4byte gDataBlock_1441
    .4byte gDataBlock_1442
    .4byte gDataBlock_1443
    .4byte gDataBlock_1444
    .4byte gDataBlock_1445
    .4byte gDataBlock_1446
    .4byte gDataBlock_1447
    .4byte gDataBlock_1448
    .4byte gDataBlock_1449
    .4byte gDataBlock_1450
    .4byte gDataBlock_1451
    .4byte gDataBlock_1452
    .4byte gDataBlock_1453
    .4byte gDataBlock_1454
    .4byte gDataBlock_1455
    .4byte gDataBlock_1456
    .4byte gDataBlock_1457
    .4byte gDataBlock_1458
    .4byte gDataBlock_1459
    .4byte gDataBlock_1460
    .4byte gDataBlock_1461
    .4byte gDataBlock_1462
    .4byte gDataBlock_1463
    .4byte gDataBlock_1464
    .4byte gDataBlock_1465
    .4byte gDataBlock_1466
    .4byte gDataBlock_1467
    .4byte gDataBlock_1468
    .4byte gDataBlock_1469
    .4byte gDataBlock_1470
    .4byte gDataBlock_1471
    .4byte gDataBlock_1472
    .4byte gDataBlock_1473
    .4byte gDataBlock_1474
    .4byte gDataBlock_1475
    .4byte gDataBlock_1476
    .4byte gDataBlock_1477
    .4byte gDataBlock_1478
    .4byte gDataBlock_1479
    .4byte gDataBlock_1480
    .4byte gDataBlock_1481
    .4byte gDataBlock_1482
    .4byte gDataBlock_1483
    .4byte gDataBlock_1484
    .4byte gDataBlock_1485
    .4byte gDataBlock_1486
    .4byte gDataBlock_1487
    .4byte gDataBlock_1488
    .4byte gDataBlock_1489
    .4byte gDataBlock_1490
    .4byte gDataBlock_1491
    .4byte gDataBlock_1492
    .4byte gDataBlock_1493
    .4byte gDataBlock_1494
    .4byte gDataBlock_1495
    .4byte gDataBlock_1496
    .4byte gDataBlock_1497
    .4byte gDataBlock_1498
    .4byte gDataBlock_1499
    .4byte gDataBlock_1500
    .4byte gDataBlock_1501
    .4byte gDataBlock_1502
    .4byte gDataBlock_1503
    .4byte gDataBlock_1504
    .4byte gDataBlock_1505
    .4byte gDataBlock_1506
    .4byte gDataBlock_1507
    .4byte gDataBlock_1508
    .4byte gDataBlock_1509
    .4byte gDataBlock_1510
    .4byte gDataBlock_1511
    .4byte gDataBlock_1512
    .4byte gDataBlock_1513
    .4byte gDataBlock_1514
    .4byte gDataBlock_1515
    .4byte gDataBlock_1516
    .4byte gDataBlock_1517
    .4byte gDataBlock_1518
    .4byte gDataBlock_1519
    .4byte gDataBlock_1520
    .4byte gDataBlock_1521
    .4byte gDataBlock_1522
    .4byte gDataBlock_1523
    .4byte gDataBlock_1524
    .4byte gDataBlock_1525
    .4byte gDataBlock_1526
    .4byte gDataBlock_1527
    .4byte gDataBlock_1528
    .4byte gDataBlock_1529
    .4byte gDataBlock_1530
    .4byte gDataBlock_1531
    .4byte gDataBlock_1532
    .4byte gDataBlock_1533
    .4byte gDataBlock_1534
    .4byte gDataBlock_1535
    .4byte gDataBlock_1536
    .4byte gDataBlock_1537
    .4byte gDataBlock_1538
    .4byte gDataBlock_1539
    .4byte gDataBlock_1540
    .4byte gDataBlock_1541
    .4byte gDataBlock_1542
    .4byte gDataBlock_1543
    .4byte gDataBlock_1544
    .4byte gDataBlock_1545
    .4byte gDataBlock_1546
    .4byte gDataBlock_1547
    .4byte gDataBlock_1548
    .4byte gDataBlock_1549
    .4byte gDataBlock_1550
    .4byte gDataBlock_1551
    .4byte gDataBlock_1552
    .4byte gDataBlock_1553
    .4byte gDataBlock_1554
    .4byte gDataBlock_1555
    .4byte gDataBlock_1556
    .4byte gDataBlock_1557
    .4byte gDataBlock_1558
    .4byte gDataBlock_1559
    .4byte gDataBlock_1560
    .4byte gDataBlock_1561
    .4byte gDataBlock_1562
    .4byte gDataBlock_1563
    .4byte gDataBlock_1564
    .4byte gDataBlock_1565
    .4byte gDataBlock_1566
    .4byte gDataBlock_1567
    .4byte gDataBlock_1568
    .4byte gDataBlock_1569
    .4byte gDataBlock_1570
    .4byte gDataBlock_1571
    .4byte gDataBlock_1572
    .4byte gDataBlock_1573
    .4byte gDataBlock_1574
    .4byte gDataBlock_1575
    .4byte gDataBlock_1576
    .4byte gDataBlock_1577
    .4byte gDataBlock_1578
    .4byte gDataBlock_1579
    .4byte gDataBlock_1580
    .4byte gDataBlock_1581
    .4byte gDataBlock_1582
    .4byte gDataBlock_1583
    .4byte gDataBlock_1584
    .4byte gDataBlock_1585
    .4byte gDataBlock_1586
    .4byte gDataBlock_1587
    .4byte gDataBlock_1588
    .4byte gDataBlock_1589
    .4byte gDataBlock_1590
    .4byte gDataBlock_1591
    .4byte gDataBlock_1592
    .4byte gDataBlock_1593
    .4byte gDataBlock_1594
    .4byte gDataBlock_1595
    .4byte gDataBlock_1596
    .4byte gDataBlock_1597
    .4byte gDataBlock_1598
    .4byte gDataBlock_1599
    .4byte gDataBlock_1600
    .4byte gDataBlock_1601
    .4byte gDataBlock_1602
    .4byte gDataBlock_1603
    .4byte gDataBlock_1604
    .4byte gDataBlock_1605
    .4byte gDataBlock_1606
    .4byte gDataBlock_1607
    .4byte gDataBlock_1608
    .4byte gDataBlock_1609
    .4byte gDataBlock_1610
    .4byte gDataBlock_1611
    .4byte gDataBlock_1612
    .4byte gDataBlock_1613
    .4byte gDataBlock_1614
    .4byte gDataBlock_1615
    .4byte gDataBlock_1616
    .4byte gDataBlock_1617
    .4byte gDataBlock_1618
    .4byte gDataBlock_1619
    .4byte gDataBlock_1620
    .4byte gDataBlock_1621
    .4byte gDataBlock_1622
    .4byte gDataBlock_1623
    .4byte gDataBlock_1624
    .4byte gDataBlock_1625
    .4byte gDataBlock_1626
    .4byte gDataBlock_1627
    .4byte gDataBlock_1628
    .4byte gDataBlock_1629
    .4byte gDataBlock_1630
    .4byte gDataBlock_1631
    .4byte gDataBlock_1632
    .4byte gDataBlock_1633
    .4byte gDataBlock_1634
    .4byte gDataBlock_1635
    .4byte gDataBlock_1636
    .4byte gDataBlock_1637
    .4byte gDataBlock_1638
    .4byte gDataBlock_1639
    .4byte gDataBlock_1640
    .4byte gDataBlock_1641
    .4byte gDataBlock_1642
    .4byte gDataBlock_1643
    .4byte gDataBlock_1644
    .4byte gDataBlock_1645
    .4byte gDataBlock_1646
    .4byte gDataBlock_1647
    .4byte gDataBlock_1648
    .4byte gDataBlock_1649
    .4byte gDataBlock_1650
    .4byte gDataBlock_1651
    .4byte gDataBlock_1652
    .4byte gDataBlock_1653
    .4byte gDataBlock_1654
    .4byte gDataBlock_1655
    .4byte gDataBlock_1656
    .4byte gDataBlock_1657
    .4byte gDataBlock_1658
    .4byte gDataBlock_1659
    .4byte gDataBlock_1660
    .4byte gDataBlock_1661
    .4byte gDataBlock_1662
    .4byte gDataBlock_1663
    .4byte gDataBlock_1664
    .4byte gDataBlock_1665
    .4byte gDataBlock_1666
    .4byte gDataBlock_1667
    .4byte gDataBlock_1668
    .4byte gDataBlock_1669
    .4byte gDataBlock_1670
    .4byte gDataBlock_1671
    .4byte gDataBlock_1672
    .4byte gDataBlock_1673
    .4byte gDataBlock_1674
    .4byte gDataBlock_1675
    .4byte gDataBlock_1676
    .4byte gDataBlock_1677
    .4byte gDataBlock_1678
    .4byte gDataBlock_1679
    .4byte gDataBlock_1680
    .4byte gDataBlock_1681
    .4byte gDataBlock_1682
    .4byte gDataBlock_1683
    .4byte gDataBlock_1684
    .4byte gDataBlock_1685
    .4byte gDataBlock_1686
    .4byte gDataBlock_1687
    .4byte gDataBlock_1688
    .4byte gDataBlock_1689
    .4byte gDataBlock_1690
    .4byte gDataBlock_1691
    .4byte gDataBlock_1692
    .4byte gDataBlock_1693
    .4byte gDataBlock_1694
    .4byte gDataBlock_1695
    .4byte gDataBlock_1696
    .4byte gDataBlock_1697
    .4byte gDataBlock_1698
    .4byte gDataBlock_1699
    .4byte gDataBlock_1700
    .4byte gDataBlock_1701
    .4byte gDataBlock_1702
    .4byte gDataBlock_1703
    .4byte gDataBlock_1704
    .4byte gDataBlock_1705
    .4byte gDataBlock_1706
    .4byte gDataBlock_1707
    .4byte gDataBlock_1708
    .4byte gDataBlock_1709
    .4byte gDataBlock_1710
    .4byte gDataBlock_1711
    .4byte gDataBlock_1712
    .4byte gDataBlock_1713
    .4byte gDataBlock_1714
    .4byte gDataBlock_1715
    .4byte gDataBlock_1716
    .4byte gDataBlock_1717
    .4byte gDataBlock_1718
    .4byte gDataBlock_1719
    .4byte gDataBlock_1720
    .4byte gDataBlock_1721
    .4byte gDataBlock_1722
    .4byte gDataBlock_1723
    .4byte gDataBlock_1724
    .4byte gDataBlock_1725
    .4byte gDataBlock_1726
    .4byte gDataBlock_1727
    .4byte gDataBlock_1728
    .4byte gDataBlock_1729
    .4byte gDataBlock_1730
    .4byte gDataBlock_1731
    .4byte gDataBlock_1732
    .4byte gDataBlock_1733
    .4byte gDataBlock_1734
    .4byte gDataBlock_1735
    .4byte gDataBlock_1736
    .4byte gDataBlock_1737
    .4byte gDataBlock_1738
    .4byte gDataBlock_1739
    .4byte gDataBlock_1740
    .4byte gDataBlock_1741
    .4byte gDataBlock_1742
    .4byte gDataBlock_1743
    .4byte gDataBlock_1744
    .4byte gDataBlock_1745
    .4byte gDataBlock_1746
    .4byte gDataBlock_1747
    .4byte gDataBlock_1748
    .4byte gDataBlock_1749
    .4byte gDataBlock_1750
    .4byte gDataBlock_1751
    .4byte gDataBlock_1752
    .4byte gDataBlock_1753
    .4byte gDataBlock_1754
    .4byte gDataBlock_1755
    .4byte gDataBlock_1756
    .4byte gDataBlock_1757
    .4byte gDataBlock_1758
    .4byte gDataBlock_1759
    .4byte gDataBlock_1760
    .4byte gDataBlock_1761
    .4byte gDataBlock_1762
    .4byte gDataBlock_1763
    .4byte gDataBlock_1764
    .4byte gDataBlock_1765
    .4byte gDataBlock_1766
    .4byte gDataBlock_1767
    .4byte gDataBlock_1768
    .4byte gDataBlock_1769
    .4byte gDataBlock_1770
    .4byte gDataBlock_1771
    .4byte gDataBlock_1772
    .4byte gDataBlock_1773
    .4byte gDataBlock_1774
    .4byte gDataBlock_1775
    .4byte gDataBlock_1776
    .4byte gDataBlock_1777
    .4byte gDataBlock_1778
    .4byte gDataBlock_1779
    .4byte gDataBlock_1780
    .4byte gDataBlock_1781
    .4byte gDataBlock_1782
    .4byte gDataBlock_1783
    .4byte gDataBlock_1784
    .4byte gDataBlock_1785
    .4byte gDataBlock_1786
    .4byte gDataBlock_1787
    .4byte gDataBlock_1788
    .4byte gDataBlock_1789
    .4byte gDataBlock_1790
    .4byte gDataBlock_1791
    .4byte gDataBlock_1792
    .4byte gDataBlock_1793
    .4byte gDataBlock_1794
    .4byte gDataBlock_1795
    .4byte gDataBlock_1796
    .4byte gDataBlock_1797
    .4byte gDataBlock_1798
    .4byte gDataBlock_1799
    .4byte gDataBlock_1800
    .4byte gDataBlock_1801
    .4byte gDataBlock_1802
    .4byte gDataBlock_1803
    .4byte gDataBlock_1804
    .4byte gDataBlock_1805
    .4byte gDataBlock_1806
    .4byte gDataBlock_1807
    .4byte gDataBlock_1808
    .4byte gDataBlock_1809
    .4byte gDataBlock_1810
    .4byte gDataBlock_1811
    .4byte gDataBlock_1812
    .4byte gDataBlock_1813
    .4byte gDataBlock_1814
    .4byte gDataBlock_1815
    .4byte gDataBlock_1816
    .4byte gDataBlock_1817
    .4byte gDataBlock_1818
    .4byte gDataBlock_1819
    .4byte gDataBlock_1820
    .4byte gDataBlock_1821
    .4byte gDataBlock_1822
    .4byte gDataBlock_1823
    .4byte gDataBlock_1824
    .4byte gDataBlock_1825
    .4byte gDataBlock_1826
    .4byte gDataBlock_1827
    .4byte gDataBlock_1828
    .4byte gDataBlock_1829
    .4byte gDataBlock_1830
    .4byte gDataBlock_1831
    .4byte gDataBlock_1832
    .4byte gDataBlock_1833
    .4byte gDataBlock_1834
    .4byte gDataBlock_1835
    .4byte gDataBlock_1836


    .global gCardColorTileB
gCardColorTileB:
    .4byte gDataBlock_1839

    .global gCardColorTileA
gCardColorTileA:
    .4byte gDataBlock_1840
    .4byte gDataBlock_1841
    .4byte gDataBlock_1842
    .4byte gDataBlock_1843
    .4byte gDataBlock_1844
    .4byte gDataBlock_1845
    .4byte gDataBlock_1846
    .4byte gDataBlock_1847
    .4byte gDataBlock_1848

    .global gDataBlock_1938
gDataBlock_1938:
    .incbin "baserom.gba", 0xE137E8, 0x1800

    .global gCardGfxTableB
gCardGfxTableB:
    .incbin "baserom.gba", 0xE14FE8, 0x1E0

    .global gCardGfxTableD
gCardGfxTableD:
    .incbin "baserom.gba", 0xE151C8, 0x2C60

    .global gCardGfxTableA
gCardGfxTableA:
    .incbin "baserom.gba", 0xE17E28, 0xF0

    .global gCardGfxTableC
gCardGfxTableC:
    .4byte gDataBlock_1850
    .4byte gDataBlock_1851
    .4byte gDataBlock_1852
    .4byte gDataBlock_1853
    .4byte gDataBlock_1854
    .4byte gDataBlock_1855
    .4byte gDataBlock_1856
    .4byte gDataBlock_1857
    .4byte gDataBlock_1858
    .4byte gDataBlock_1859
    .4byte gDataBlock_1860
    .4byte gDataBlock_1861

    .global gCardBorderTilePtrs
gCardBorderTilePtrs:
    .incbin "baserom.gba", 0xE17F48, 0x28
    .global gCardGfxPtrTable
gCardGfxPtrTable:
    .incbin "baserom.gba", 0xE17F70, 0xC84
    .global gDataPtr_08E18BF4
gDataPtr_08E18BF4:
    .4byte gDataPtr_089A8D20
    .4byte gDataPtr_089A8F18
    .4byte gDataPtr_089A9110
    .4byte gDataPtr_089A9308
    .4byte gDataPtr_089A9500
    .4byte gDataPtr_089A96F8
    .4byte gDataPtr_089A98F0
    .4byte gDataPtr_089A9AE8
    .4byte gDataPtr_089A9CE0
    .4byte gDataPtr_089A9ED8
    .4byte gDataPtr_089AA0D0
    .4byte gDataPtr_089AA2C8
    .4byte gDataPtr_089AA4C0
    .4byte gDataPtr_089AA6B8
    .4byte gDataPtr_089AA8B0
    .4byte gDataPtr_089AAAA8
    .4byte gDataPtr_089AACA0
    .4byte gDataPtr_089AAE98
    .4byte gDataPtr_089AB090
    .4byte gDataPtr_089AB288
    .4byte gDataPtr_089AB480
    .global gDataPtr_08E18C48
gDataPtr_08E18C48:
    .4byte gDataPtr_089AB678
    .4byte gDataPtr_089AB870
    .4byte gDataPtr_089ABA68
    .4byte gDataPtr_089ABC60
    .4byte gDataPtr_089ABE58
    .4byte gDataPtr_089AC050
    .4byte gDataPtr_089AC248
    .4byte gDataPtr_089AC440
    .4byte gDataPtr_089AC638
    .4byte gDataPtr_089AC830
    .4byte gDataPtr_089ACA28
    .global gDataPtr_08E18C74
gDataPtr_08E18C74:
    .4byte gDataPtr_089ACC20
    .4byte gDataPtr_089ACE18
    .4byte gDataPtr_089AD010
    .4byte gDataPtr_089AD208
    .4byte gDataPtr_089AD400
    .4byte gDataPtr_089AD5F8
    .4byte gDataPtr_089AD7F0
    .4byte gDataPtr_089AD9E8
    .4byte gDataPtr_089ADBE0
    .4byte gDataPtr_089ADDD8
    .4byte gDataPtr_089ADFD0
    .global gDataPtr_08E18CA0
gDataPtr_08E18CA0:
    .4byte gDataPtr_089AE1C8
    .4byte gDataPtr_089AE3C0
    .4byte gDataPtr_089AE5B8
    .4byte gDataPtr_089AE7B0
    .4byte gDataPtr_089AE9A8
    .4byte gDataPtr_089AEBA0
    .4byte gDataPtr_089AED98
    .4byte gDataPtr_089AEF90
    .4byte gDataPtr_089AF188
    .global gDataPtr_08E18CC4
gDataPtr_08E18CC4:
    .4byte gDataPtr_089AF380
    .4byte gDataPtr_089AF578
    .4byte gDataPtr_089AF770
    .4byte gDataPtr_089AF968
    .4byte gDataPtr_089AFB60
    .4byte gDataPtr_089AFD58
    .4byte gDataPtr_089AFF50
    .4byte gDataPtr_089B0148
    .4byte gDataPtr_089B0340
    .4byte gDataPtr_089B0538
    .global gDataPtr_08E18CEC
gDataPtr_08E18CEC:
    .4byte gDataPtr_089B0730
    .4byte gDataPtr_089B0928
    .4byte gDataPtr_089B0B20
    .4byte gDataPtr_089B0D18
    .4byte gDataPtr_089B0F10
    .4byte gDataPtr_089B1108
    .4byte gDataPtr_089B1300
    .4byte gDataPtr_089B14F8
    .4byte gDataPtr_089B16F0
    .4byte gDataPtr_089B18E8
    .global gDataPtr_08E18D14
gDataPtr_08E18D14:
    .4byte gDataPtr_089B1AE0
    .4byte gDataPtr_089B1CD8
    .4byte gDataPtr_089B1ED0
    .4byte gDataPtr_089B20C8
    .4byte gDataPtr_089B22C0
    .4byte gDataPtr_089B24B8
    .4byte gDataPtr_089B26B0
    .4byte gDataPtr_089B28A8
    .4byte gDataPtr_089B2AA0
    .4byte gDataPtr_089B2C98
    .4byte gDataPtr_089B2E90
    .4byte gDataPtr_089B3088
    .4byte gDataPtr_089B3280
    .4byte gDataPtr_089B3478
    .4byte gDataPtr_089B3670
    .4byte gDataPtr_089B3868
    .4byte gDataPtr_089B3A60
    .global gDataPtr_08E18D58
gDataPtr_08E18D58:
    .4byte gDataPtr_089B3C58
    .4byte gDataPtr_089B3E50
    .4byte gDataPtr_089B4048
    .4byte gDataPtr_089B4240
    .4byte gDataPtr_089B4438
    .4byte gDataPtr_089B4630
    .4byte gDataPtr_089B4828
    .4byte gDataPtr_089B4A20
    .4byte gDataPtr_089B4C18
    .4byte gDataPtr_089B4E10
    .4byte gDataPtr_089B5008
    .4byte gDataPtr_089B5200
    .4byte gDataPtr_089B53F8
    .4byte gDataPtr_089B55F0
    .4byte gDataPtr_089B57E8
    .global gDataPtr_08E18D94
gDataPtr_08E18D94:
    .4byte gDataPtr_089B59E0
    .4byte gDataPtr_089B5BD8
    .global gDataPtr_08E18D9C
gDataPtr_08E18D9C:
    .4byte gDataPtr_089B5DD0
    .4byte gDataPtr_089B5FC8
    .4byte gDataPtr_089B61C0
    .global gDataPtr_08E18DA8
gDataPtr_08E18DA8:
    .4byte gDataPtr_089B63B8
    .4byte gDataPtr_089B65B0
    .4byte gDataPtr_089B67A8
    .4byte gDataPtr_089B69A0
    .global gDataPtr_08E18DB8
gDataPtr_08E18DB8:
    .4byte gDataPtr_089B6B98
    .4byte gDataPtr_089B6D90
    .4byte gDataPtr_089B6F88
    .4byte gDataPtr_089B7180
    .global gDataPtr_08E18DC8
gDataPtr_08E18DC8:
    .4byte gDataPtr_089B7378
    .4byte gDataPtr_089B7570
    .4byte gDataPtr_089B7768
    .4byte gDataPtr_089B7960
    .4byte gDataPtr_089B7B58
    .4byte gDataPtr_089B7D50
    .4byte gDataPtr_089B7F48
    .4byte gDataPtr_089B8140
    .4byte gDataPtr_089B8338
    .4byte gDataPtr_089B8530
    .4byte gDataPtr_089B8728
    .4byte gDataPtr_089B8920
    .4byte gDataPtr_089B8B18
    .4byte gDataPtr_089B8D10
    .4byte gDataPtr_089B8F08
    .global gDataPtr_08E18E04
gDataPtr_08E18E04:
    .4byte gDataPtr_089B9100
    .4byte gDataPtr_089B92F8
    .4byte gDataPtr_089B94F0
    .4byte gDataPtr_089B96E8
    .global gDataPtr_08E18E14
gDataPtr_08E18E14:
    .4byte gDataPtr_089B98E0
    .4byte gDataPtr_089B9AD8
    .4byte gDataPtr_089B9CD0
    .4byte gDataPtr_089B9EC8
    .4byte gDataPtr_089BA0C0
    .4byte gDataPtr_089BA2B8
    .4byte gDataPtr_089BA4B0
    .4byte gDataPtr_089BA6A8
    .4byte gDataPtr_089BA8A0
    .4byte gDataPtr_089BAA98
    .4byte gDataPtr_089BAC90
    .global gDataPtr_08E18E40
gDataPtr_08E18E40:
    .4byte gDataPtr_089BAE88
    .4byte gDataPtr_089BB080
    .4byte gDataPtr_089BB278
    .4byte gDataPtr_089BB470
    .4byte gDataPtr_089BB668
    .4byte gDataPtr_089BB860
    .global gDataPtr_08E18E58
gDataPtr_08E18E58:
    .4byte gDataPtr_089BBA58
    .4byte gDataPtr_089BBC50
    .4byte gDataPtr_089BBE48
    .4byte gDataPtr_089BC040
    .4byte gDataPtr_089BC238
    .4byte gDataPtr_089BC430
    .4byte gDataPtr_089BC628
    .4byte gDataPtr_089BC820
    .4byte gDataPtr_089BCA18
    .4byte gDataPtr_089BCC10
    .4byte gDataPtr_089BCE08
    .4byte gDataPtr_089BD000
    .global gDataPtr_08E18E88
gDataPtr_08E18E88:
    .4byte gDataPtr_089BD1F8
    .4byte gDataPtr_089BD3F0
    .4byte gDataPtr_089BD5E8
    .4byte gDataPtr_089BD7E0
    .4byte gDataPtr_089BD9D8
    .4byte gDataPtr_089BDBD0
    .4byte gDataPtr_089BDDC8
    .4byte gDataPtr_089BDFC0
    .4byte gDataPtr_089BE1B8
    .global gDataPtr_08E18EAC
gDataPtr_08E18EAC:
    .4byte gDataPtr_089BE3B0
    .4byte gDataPtr_089BE5A8
    .4byte gDataPtr_089BE7A0
    .4byte gDataPtr_089BE998
    .4byte gDataPtr_089BEB90
    .4byte gDataPtr_089BED88
    .global gDataPtr_08E18EC4
gDataPtr_08E18EC4:
    .4byte gDataPtr_089BEF80
    .4byte gDataPtr_089BF178
    .4byte gDataPtr_089BF370
    .4byte gDataPtr_089BF568
    .global gDataPtr_08E18ED4
gDataPtr_08E18ED4:
    .4byte gDataPtr_089BF760
    .4byte gDataPtr_089BF958
    .4byte gDataPtr_089BFB50
    .4byte gDataPtr_089BFD48
    .4byte gDataPtr_089BFF40
    .4byte gDataPtr_089C0138
    .global gDataPtr_08E18EEC
gDataPtr_08E18EEC:
    .4byte gDataPtr_089C0330
    .4byte gDataPtr_089C0528
    .4byte gDataPtr_089C0720
    .4byte gDataPtr_089C0918
    .4byte gDataPtr_089C0B10
    .4byte gDataPtr_089C0D08
    .4byte gDataPtr_089C0F00
    .4byte gDataPtr_089C10F8
    .global gDataPtr_08E18F0C
gDataPtr_08E18F0C:
    .4byte gDataPtr_089C12F0
    .4byte gDataPtr_089C14E8
    .4byte gDataPtr_089C16E0
    .4byte gDataPtr_089C18D8
    .4byte gDataPtr_089C1AD0
    .4byte gDataPtr_089C1CC8
    .4byte gDataPtr_089C1EC0
    .4byte gDataPtr_089C20B8
    .4byte gDataPtr_089C22B0
    .4byte gDataPtr_089C24A8
    .global gDataPtr_08E18F34
gDataPtr_08E18F34:
    .4byte gDataPtr_089C26A0
    .4byte gDataPtr_089C2898
    .4byte gDataPtr_089C2A90
    .4byte gDataPtr_089C2C88
    .4byte gDataPtr_089C2E80
    .4byte gDataPtr_089C3078
    .4byte gDataPtr_089C3270
    .4byte gDataPtr_089C3468
    .4byte gDataPtr_089C3660
    .4byte gDataPtr_089C3858
    .4byte gDataPtr_089C3A50
    .global gDataPtr_08E18F60
gDataPtr_08E18F60:
    .4byte gDataPtr_089C3C48
    .4byte gDataPtr_089C3E40
    .4byte gDataPtr_089C4038
    .4byte gDataPtr_089C4230
    .4byte gDataPtr_089C4428
    .4byte gDataPtr_089C4620
    .global gDataPtr_08E18F78
gDataPtr_08E18F78:
    .4byte gDataPtr_089C4818
    .4byte gDataPtr_089C4A10
    .4byte gDataPtr_089C4C08
    .4byte gDataPtr_089C4E00
    .global gDataPtr_08E18F88
gDataPtr_08E18F88:
    .4byte gDataPtr_089C4FF8
    .4byte gDataPtr_089C51F0
    .4byte gDataPtr_089C53E8
    .4byte gDataPtr_089C55E0
    .4byte gDataPtr_089C57D8
    .4byte gDataPtr_089C59D0
    .4byte gDataPtr_089C5BC8
    .4byte gDataPtr_089C5DC0
    .4byte gDataPtr_089C5FB8
    .4byte gDataPtr_089C61B0
    .4byte gDataPtr_089C63A8
    .4byte gDataPtr_089C65A0
    .global gDataPtr_08E18FB8
gDataPtr_08E18FB8:
    .4byte gDataPtr_089C6798
    .4byte gDataPtr_089C6990
    .4byte gDataPtr_089C6B88
    .global gDataPtr_08E18FC4
gDataPtr_08E18FC4:
    .4byte gDataPtr_089C6D80
    .4byte gDataPtr_089C6F78
    .4byte gDataPtr_089C7170
    .4byte gDataPtr_089C7368
    .4byte gDataPtr_089C7560
    .global gDataPtr_08E18FD8
gDataPtr_08E18FD8:
    .4byte gDataPtr_089C7758
    .4byte gDataPtr_089C7950
    .4byte gDataPtr_089C7B48
    .4byte gDataPtr_089C7D40
    .4byte gDataPtr_089C7F38
    .4byte gDataPtr_089C8130
    .4byte gDataPtr_089C8328
    .4byte gDataPtr_089C8520
    .4byte gDataPtr_089C8718
    .global gDataPtr_08E18FFC
gDataPtr_08E18FFC:
    .4byte gDataPtr_089C8910
    .4byte gDataPtr_089C8B08
    .4byte gDataPtr_089C8D00
    .global gDataPtr_08E19008
gDataPtr_08E19008:
    .4byte gDataPtr_089C8EF8
    .4byte gDataPtr_089C90F0
    .4byte gDataPtr_089C92E8
    .4byte gDataPtr_089C94E0
    .4byte gDataPtr_089C96D8
    .4byte gDataPtr_089C98D0
    .4byte gDataPtr_089C9AC8
    .4byte gDataPtr_089C9CC0
    .4byte gDataPtr_089C9EB8
    .4byte gDataPtr_089CA0B0
    .4byte gDataPtr_089CA2A8
    .global gDataPtr_08E19034
gDataPtr_08E19034:
    .4byte gDataPtr_089CA4A0
    .4byte gDataPtr_089CA698
    .4byte gDataPtr_089CA890
    .4byte gDataPtr_089CAA88
    .4byte gDataPtr_089CAC80
    .4byte gDataPtr_089CAE78
    .4byte gDataPtr_089CB070
    .4byte gDataPtr_089CB268
    .4byte gDataPtr_089CB460
    .4byte gDataPtr_089CB658
    .4byte gDataPtr_089CB850
    .global gDataPtr_08E19060
gDataPtr_08E19060:
    .4byte gDataPtr_089CBA48
    .4byte gDataPtr_089CBC40
    .4byte gDataPtr_089CBE38
    .4byte gDataPtr_089CC030
    .4byte gDataPtr_089CC228
    .4byte gDataPtr_089CC420
    .4byte gDataPtr_089CC618
    .global gDataPtr_08E1907C
gDataPtr_08E1907C:
    .4byte gDataPtr_089CC810
    .4byte gDataPtr_089CCA08
    .4byte gDataPtr_089CCC00
    .4byte gDataPtr_089CCDF8
    .4byte gDataPtr_089CCFF0
    .4byte gDataPtr_089CD1E8
    .global gDataPtr_08E19094
gDataPtr_08E19094:
    .4byte gDataPtr_089CD3E0
    .4byte gDataPtr_089CD5D8
    .4byte gDataPtr_089CD7D0
    .4byte gDataPtr_089CD9C8
    .4byte gDataPtr_089CDBC0
    .4byte gDataPtr_089CDDB8
    .4byte gDataPtr_089CDFB0
    .global gDataPtr_08E190B0
gDataPtr_08E190B0:
    .4byte gDataPtr_089CE1A8
    .4byte gDataPtr_089CE3A0
    .4byte gDataPtr_089CE598
    .4byte gDataPtr_089CE790
    .global gDataPtr_08E190C0
gDataPtr_08E190C0:
    .4byte gDataPtr_089CE988
    .4byte gDataPtr_089CEB80
    .4byte gDataPtr_089CED78
    .4byte gDataPtr_089CEF70
    .4byte gDataPtr_089CF168
    .4byte gDataPtr_089CF360
    .4byte gDataPtr_089CF558
    .4byte gDataPtr_089CF750
    .global gDataPtr_08E190E0
gDataPtr_08E190E0:
    .4byte gDataPtr_089CF948
    .4byte gDataPtr_089CFB40
    .4byte gDataPtr_089CFD38
    .4byte gDataPtr_089CFF30
    .4byte gDataPtr_089D0128
    .4byte gDataPtr_089D0320
    .4byte gDataPtr_089D0518
    .4byte gDataPtr_089D0710
    .global gDataPtr_08E19100
gDataPtr_08E19100:
    .4byte gDataPtr_089D0908
    .4byte gDataPtr_089D0B00
    .4byte gDataPtr_089D0CF8
    .4byte gDataPtr_089D0EF0
    .4byte gDataPtr_089D10E8
    .4byte gDataPtr_089D12E0
    .4byte gDataPtr_089D14D8
    .4byte gDataPtr_089D16D0
    .4byte gDataPtr_089D18C8
    .global gDataPtr_08E19124
gDataPtr_08E19124:
    .4byte gDataPtr_089D1AC0
    .4byte gDataPtr_089D1CB8
    .4byte gDataPtr_089D1EB0
    .4byte gDataPtr_089D20A8
    .global gDataPtr_08E19134
gDataPtr_08E19134:
    .4byte gDataPtr_089D22A0
    .4byte gDataPtr_089D2498
    .4byte gDataPtr_089D2690
    .global gDataPtr_08E19140
gDataPtr_08E19140:
    .4byte gDataPtr_089D2888
    .4byte gDataPtr_089D2A80
    .4byte gDataPtr_089D2C78
    .4byte gDataPtr_089D2E70
    .4byte gDataPtr_089D3068
    .global gDataPtr_08E19154
gDataPtr_08E19154:
    .4byte gDataPtr_089D3260
    .4byte gDataPtr_089D3458
    .4byte gDataPtr_089D3650
    .4byte gDataPtr_089D3848
    .global gDataPtr_08E19164
gDataPtr_08E19164:
    .4byte gDataPtr_089D3A40
    .4byte gDataPtr_089D3C38
    .global gDataPtr_08E1916C
gDataPtr_08E1916C:
    .4byte gDataPtr_089D3E30
    .4byte gDataPtr_089D4028
    .global gDataPtr_08E19174
gDataPtr_08E19174:
    .4byte gDataPtr_089D4220
    .4byte gDataPtr_089D4418
    .global gDataPtr_08E1917C
gDataPtr_08E1917C:
    .4byte gDataPtr_089D4610
    .4byte gDataPtr_089D4808
    .4byte gDataPtr_089D4A00
    .global gDataPtr_08E19188
gDataPtr_08E19188:
    .4byte gDataPtr_089D4BF8
    .4byte gDataPtr_089D4DF0
    .4byte gDataPtr_089D4FE8
    .4byte gDataPtr_089D51E0
    .4byte gDataPtr_089D53D8
    .4byte gDataPtr_089D55D0
    .4byte gDataPtr_089D57C8
    .global gDataPtr_08E191A4
gDataPtr_08E191A4:
    .4byte gDataPtr_089D59C0
    .4byte gDataPtr_089D5BB8
    .global gDataPtr_08E191AC
gDataPtr_08E191AC:
    .4byte gDataPtr_089D5DB0
    .4byte gDataPtr_089D5FA8
    .4byte gDataPtr_089D61A0
    .4byte gDataPtr_089D6398
    .global gDataPtr_08E191BC
gDataPtr_08E191BC:
    .4byte gDataPtr_089D6590
    .4byte gDataPtr_089D6788
    .4byte gDataPtr_089D6980
    .4byte gDataPtr_089D6B78
    .4byte gDataPtr_089D6D70
    .4byte gDataPtr_089D6F68
    .4byte gDataPtr_089D7160
    .4byte gDataPtr_089D7358
    .4byte gDataPtr_089D7550
    .4byte gDataPtr_089D7748
    .4byte gDataPtr_089D7940
    .global gDataPtr_08E191E8
gDataPtr_08E191E8:
    .4byte gDataPtr_089D7B38
    .4byte gDataPtr_089D7D30
    .global gDataPtr_08E191F0
gDataPtr_08E191F0:
    .4byte gDataPtr_089D7F28
    .4byte gDataPtr_089D8120
    .4byte gDataPtr_089D8318
    .global gDataPtr_08E191FC
gDataPtr_08E191FC:
    .4byte gDataPtr_089D8510
    .4byte gDataPtr_089D8708
    .4byte gDataPtr_089D8900
    .4byte gDataPtr_089D8AF8
    .global gDataPtr_08E1920C
gDataPtr_08E1920C:
    .4byte gDataPtr_089D8CF0
    .4byte gDataPtr_089D8EE8
    .4byte gDataPtr_089D90E0
    .4byte gDataPtr_089D92D8
    .4byte gDataPtr_089D94D0
    .global gDataPtr_08E19220
gDataPtr_08E19220:
    .4byte gDataPtr_089D96C8
    .4byte gDataPtr_089D98C0
    .4byte gDataPtr_089D9AB8
    .global gDataPtr_08E1922C
gDataPtr_08E1922C:
    .4byte gDataPtr_089D9CB0
    .4byte gDataPtr_089D9EA8
    .4byte gDataPtr_089DA0A0
    .4byte gDataPtr_089DA298
    .4byte gDataPtr_089DA490
    .global gDataPtr_08E19240
gDataPtr_08E19240:
    .4byte gDataPtr_089DA688
    .global gDataPtr_08E19244
gDataPtr_08E19244:
    .4byte gDataPtr_089DA880
    .4byte gDataPtr_089DAA78
    .4byte gDataPtr_089DAC70
    .4byte gDataPtr_089DAE68
    .4byte gDataPtr_089DB060
    .4byte gDataPtr_089DB258
    .global gDataPtr_08E1925C
gDataPtr_08E1925C:
    .4byte gDataPtr_089DB450
    .4byte gDataPtr_089DB648
    .4byte gDataPtr_089DB840
    .4byte gDataPtr_089DBA38
    .4byte gDataPtr_089DBC30
    .4byte gDataPtr_089DBE28
    .global gMapData
gMapData:
    .4byte gDataPtr_08E18BF4
    .4byte gDataPtr_08E18C48
    .4byte gDataPtr_08E18C74
    .4byte gDataPtr_08E18CA0
    .4byte gDataPtr_08E18CC4
    .4byte gDataPtr_08E18CEC
    .4byte gDataPtr_08E18D14
    .4byte gDataPtr_08E18D58
    .4byte gDataPtr_08E18D94
    .4byte gDataPtr_08E18D9C
    .4byte gDataPtr_08E18DA8
    .4byte gDataPtr_08E18DB8
    .4byte gDataPtr_08E18DC8
    .4byte gDataPtr_08E18E04
    .4byte gDataPtr_08E18E14
    .4byte gDataPtr_08E18E40
    .4byte gDataPtr_08E18E58
    .4byte gDataPtr_08E18E88
    .4byte gDataPtr_08E18EAC
    .4byte gDataPtr_08E18EC4
    .4byte gDataPtr_08E18ED4
    .4byte gDataPtr_08E18EEC
    .4byte gDataPtr_08E18F0C
    .4byte gDataPtr_08E18F34
    .4byte gDataPtr_08E18F60
    .4byte gDataPtr_08E18F78
    .4byte gDataPtr_08E18F88
    .4byte gDataPtr_08E18FB8
    .4byte gDataPtr_08E18FC4
    .4byte gDataPtr_08E18FD8
    .4byte gDataPtr_08E18FFC
    .4byte gDataPtr_08E19008
    .4byte gDataPtr_08E19034
    .4byte gDataPtr_08E19060
    .4byte gDataPtr_08E1907C
    .4byte gDataPtr_08E19094
    .4byte gDataPtr_08E190B0
    .4byte gDataPtr_08E190C0
    .4byte gDataPtr_08E190E0
    .4byte gDataPtr_08E19100
    .4byte gDataPtr_08E19124
    .4byte gDataPtr_08E19134
    .4byte gDataPtr_08E19140
    .4byte gDataPtr_08E19154
    .4byte gDataPtr_08E19164
    .4byte gDataPtr_08E1916C
    .4byte gDataPtr_08E19174
    .4byte gDataPtr_08E1917C
    .4byte gDataPtr_08E19188
    .4byte gDataPtr_08E191A4
    .4byte gDataPtr_08E191AC
    .4byte gDataPtr_08E191BC
    .4byte gDataPtr_08E191E8
    .4byte gDataPtr_08E191F0
    .4byte gDataPtr_08E191FC
    .4byte gDataPtr_08E1920C
    .4byte gDataPtr_08E19220
    .4byte gDataPtr_08E1922C
    .4byte gDataPtr_08E19240
    .4byte gDataPtr_08E19244
    .4byte gDataPtr_08E1925C
    .global gDataPtr_08E19368
gDataPtr_08E19368:
    .incbin "baserom.gba", 0xE19368, 0x62C
    .global gDataPtr_08E19994
gDataPtr_08E19994:
    .incbin "baserom.gba", 0xE19994, 0x266
    .global gDataPtr_08E19BFA
gDataPtr_08E19BFA:
    .incbin "baserom.gba", 0xE19BFA, 0x4
    .global gDataPtr_08E19BFE
gDataPtr_08E19BFE:
    .incbin "baserom.gba", 0xE19BFE, 0x4
    .global gDataPtr_08E19C02
gDataPtr_08E19C02:
    .incbin "baserom.gba", 0xE19C02, 0x31
    .global gDataPtr_08E19C33
gDataPtr_08E19C33:
    .incbin "baserom.gba", 0xE19C33, 0x8E7
    .global gDataPtr_08E1A51A
gDataPtr_08E1A51A:
    .incbin "baserom.gba", 0xE1A51A, 0x440
    .global gDataPtr_08E1A95A
gDataPtr_08E1A95A:
    .incbin "baserom.gba", 0xE1A95A, 0x55
    .global gDataPtr_08E1A9AF
gDataPtr_08E1A9AF:
    .incbin "baserom.gba", 0xE1A9AF, 0x229
    .global gDataPtr_08E1ABD8
gDataPtr_08E1ABD8:
    .incbin "baserom.gba", 0xE1ABD8, 0x99C
    .global gDataPtr_08E1B574
gDataPtr_08E1B574:
    .incbin "baserom.gba", 0xE1B574, 0x5EF
    .global gDataPtr_08E1BB63
gDataPtr_08E1BB63:
    .incbin "baserom.gba", 0xE1BB63, 0x55
    .global gDataPtr_08E1BBB8
gDataPtr_08E1BBB8:
    .incbin "baserom.gba", 0xE1BBB8, 0x21A
    .global gDataPtr_08E1BDD2
gDataPtr_08E1BDD2:
    .incbin "baserom.gba", 0xE1BDD2, 0x2DD
    .global gDataPtr_08E1C0AF
gDataPtr_08E1C0AF:
    .incbin "baserom.gba", 0xE1C0AF, 0x6AA
    .global gDataPtr_08E1C759
gDataPtr_08E1C759:
    .incbin "baserom.gba", 0xE1C759, 0x223
    .global gDataPtr_08E1C97C
gDataPtr_08E1C97C:
    .incbin "baserom.gba", 0xE1C97C, 0x4
    .global gDataPtr_08E1C980
gDataPtr_08E1C980:
    .incbin "baserom.gba", 0xE1C980, 0x4
    .global gDataPtr_08E1C984
gDataPtr_08E1C984:
    .incbin "baserom.gba", 0xE1C984, 0x212
    .global gDataPtr_08E1CB96
gDataPtr_08E1CB96:
    .incbin "baserom.gba", 0xE1CB96, 0x8
    .global gDataPtr_08E1CB9E
gDataPtr_08E1CB9E:
    .incbin "baserom.gba", 0xE1CB9E, 0x1680
    .global gDataPtr_08E1E21E
gDataPtr_08E1E21E:
    .incbin "baserom.gba", 0xE1E21E, 0x9A
    .global gDataPtr_08E1E2B8
gDataPtr_08E1E2B8:
    .incbin "baserom.gba", 0xE1E2B8, 0x450
    .global gDataPtr_08E1E708
gDataPtr_08E1E708:
    .incbin "baserom.gba", 0xE1E708, 0x38C
    .global gDataPtr_08E1EA94
gDataPtr_08E1EA94:
    .incbin "baserom.gba", 0xE1EA94, 0x671
    .global gDataPtr_08E1F105
gDataPtr_08E1F105:
    .incbin "baserom.gba", 0xE1F105, 0x266
    .global gDataPtr_08E1F36B
gDataPtr_08E1F36B:
    .incbin "baserom.gba", 0xE1F36B, 0x4
    .global gDataPtr_08E1F36F
gDataPtr_08E1F36F:
    .incbin "baserom.gba", 0xE1F36F, 0x4
    .global gDataPtr_08E1F373
gDataPtr_08E1F373:
    .incbin "baserom.gba", 0xE1F373, 0xC87
    .global gDataPtr_08E1FFFA
gDataPtr_08E1FFFA:
    .incbin "baserom.gba", 0xE1FFFA, 0x651
    .global gDataPtr_08E2064B
gDataPtr_08E2064B:
    .incbin "baserom.gba", 0xE2064B, 0x256
    .global gDataPtr_08E208A1
gDataPtr_08E208A1:
    .incbin "baserom.gba", 0xE208A1, 0x4
    .global gDataPtr_08E208A5
gDataPtr_08E208A5:
    .incbin "baserom.gba", 0xE208A5, 0x56E
    .global gDataPtr_08E20E13
gDataPtr_08E20E13:
    .incbin "baserom.gba", 0xE20E13, 0x8
    .global gDataPtr_08E20E1B
gDataPtr_08E20E1B:
    .incbin "baserom.gba", 0xE20E1B, 0x8B8
    .global gDataPtr_08E216D3
gDataPtr_08E216D3:
    .incbin "baserom.gba", 0xE216D3, 0x2A6
    .global gDataPtr_08E21979
gDataPtr_08E21979:
    .incbin "baserom.gba", 0xE21979, 0x10B
    .global gDataPtr_08E21A84
gDataPtr_08E21A84:
    .incbin "baserom.gba", 0xE21A84, 0x6DE
    .global gDataPtr_08E22162
gDataPtr_08E22162:
    .incbin "baserom.gba", 0xE22162, 0x18AD
    .global gDataPtr_08E23A0F
gDataPtr_08E23A0F:
    .incbin "baserom.gba", 0xE23A0F, 0x28F
    .global gDataPtr_08E23C9E
gDataPtr_08E23C9E:
    .incbin "baserom.gba", 0xE23C9E, 0x4
    .global gDataPtr_08E23CA2
gDataPtr_08E23CA2:
    .incbin "baserom.gba", 0xE23CA2, 0x4
    .global gDataPtr_08E23CA6
gDataPtr_08E23CA6:
    .incbin "baserom.gba", 0xE23CA6, 0xCCE
    .global gDataPtr_08E24974
gDataPtr_08E24974:
    .incbin "baserom.gba", 0xE24974, 0x818
    .global gDataPtr_08E2518C
gDataPtr_08E2518C:
    .incbin "baserom.gba", 0xE2518C, 0x24E
    .global gDataPtr_08E253DA
gDataPtr_08E253DA:
    .incbin "baserom.gba", 0xE253DA, 0x4
    .global gDataPtr_08E253DE
gDataPtr_08E253DE:
    .incbin "baserom.gba", 0xE253DE, 0x4
    .global gDataPtr_08E253E2
gDataPtr_08E253E2:
    .incbin "baserom.gba", 0xE253E2, 0x6D2
    .global gDataPtr_08E25AB4
gDataPtr_08E25AB4:
    .incbin "baserom.gba", 0xE25AB4, 0x7A5
    .global gDataPtr_08E26259
gDataPtr_08E26259:
    .incbin "baserom.gba", 0xE26259, 0x255
    .global gDataPtr_08E264AE
gDataPtr_08E264AE:
    .incbin "baserom.gba", 0xE264AE, 0x4
    .global gDataPtr_08E264B2
gDataPtr_08E264B2:
    .incbin "baserom.gba", 0xE264B2, 0x4
    .global gDataPtr_08E264B6
gDataPtr_08E264B6:
    .incbin "baserom.gba", 0xE264B6, 0x4
    .global gDataPtr_08E264BA
gDataPtr_08E264BA:
    .incbin "baserom.gba", 0xE264BA, 0x4
    .global gDataPtr_08E264BE
gDataPtr_08E264BE:
    .incbin "baserom.gba", 0xE264BE, 0x4
    .global gDataPtr_08E264C2
gDataPtr_08E264C2:
    .incbin "baserom.gba", 0xE264C2, 0x4
    .global gDataPtr_08E264C6
gDataPtr_08E264C6:
    .incbin "baserom.gba", 0xE264C6, 0x6BD
    .global gDataPtr_08E26B83
gDataPtr_08E26B83:
    .incbin "baserom.gba", 0xE26B83, 0x1B3
    .global gDataPtr_08E26D36
gDataPtr_08E26D36:
    .incbin "baserom.gba", 0xE26D36, 0x3BE
    .global gDataPtr_08E270F4
gDataPtr_08E270F4:
    .incbin "baserom.gba", 0xE270F4, 0xC10
    .global gDataPtr_08E27D04
gDataPtr_08E27D04:
    .incbin "baserom.gba", 0xE27D04, 0xF79
    .global gDataPtr_08E28C7D
gDataPtr_08E28C7D:
    .incbin "baserom.gba", 0xE28C7D, 0x1C6
    .global gDataPtr_08E28E43
gDataPtr_08E28E43:
    .incbin "baserom.gba", 0xE28E43, 0x457
    .global gDataPtr_08E2929A
gDataPtr_08E2929A:
    .incbin "baserom.gba", 0xE2929A, 0x1F5
    .global gDataPtr_08E2948F
gDataPtr_08E2948F:
    .incbin "baserom.gba", 0xE2948F, 0x4C9
    .global gDataPtr_08E29958
gDataPtr_08E29958:
    .incbin "baserom.gba", 0xE29958, 0x156A
    .global gDataPtr_08E2AEC2
gDataPtr_08E2AEC2:
    .incbin "baserom.gba", 0xE2AEC2, 0x810
    .global gDataPtr_08E2B6D2
gDataPtr_08E2B6D2:
    .incbin "baserom.gba", 0xE2B6D2, 0xD
    .global gDataPtr_08E2B6DF
gDataPtr_08E2B6DF:
    .incbin "baserom.gba", 0xE2B6DF, 0xA73
    .global gDataPtr_08E2C152
gDataPtr_08E2C152:
    .incbin "baserom.gba", 0xE2C152, 0x1D4
    .global gDataPtr_08E2C326
gDataPtr_08E2C326:
    .incbin "baserom.gba", 0xE2C326, 0x2C4
    .global gDataPtr_08E2C5EA
gDataPtr_08E2C5EA:
    .incbin "baserom.gba", 0xE2C5EA, 0x698
    .global gDataPtr_08E2CC82
gDataPtr_08E2CC82:
    .incbin "baserom.gba", 0xE2CC82, 0x34F
    .global gDataPtr_08E2CFD1
gDataPtr_08E2CFD1:
    .incbin "baserom.gba", 0xE2CFD1, 0x584
    .global gDataPtr_08E2D555
gDataPtr_08E2D555:
    .incbin "baserom.gba", 0xE2D555, 0xCC3
    .global gDataPtr_08E2E218
gDataPtr_08E2E218:
    .incbin "baserom.gba", 0xE2E218, 0x4
    .global gDataPtr_08E2E21C
gDataPtr_08E2E21C:
    .incbin "baserom.gba", 0xE2E21C, 0x4
    .global gDataPtr_08E2E220
gDataPtr_08E2E220:
    .incbin "baserom.gba", 0xE2E220, 0x4
    .global gDataPtr_08E2E224
gDataPtr_08E2E224:
    .incbin "baserom.gba", 0xE2E224, 0x203
    .global gDataPtr_08E2E427
gDataPtr_08E2E427:
    .incbin "baserom.gba", 0xE2E427, 0x335
    .global gDataPtr_08E2E75C
gDataPtr_08E2E75C:
    .incbin "baserom.gba", 0xE2E75C, 0x1C8
    .global gDataPtr_08E2E924
gDataPtr_08E2E924:
    .incbin "baserom.gba", 0xE2E924, 0x5C8
    .global gDataPtr_08E2EEEC
gDataPtr_08E2EEEC:
    .incbin "baserom.gba", 0xE2EEEC, 0x13E
    .global gDataPtr_08E2F02A
gDataPtr_08E2F02A:
    .incbin "baserom.gba", 0xE2F02A, 0x121
    .global gDataPtr_08E2F14B
gDataPtr_08E2F14B:
    .incbin "baserom.gba", 0xE2F14B, 0xFF
    .global gDataPtr_08E2F24A
gDataPtr_08E2F24A:
    .incbin "baserom.gba", 0xE2F24A, 0x1B8
    .global gDataPtr_08E2F402
gDataPtr_08E2F402:
    .incbin "baserom.gba", 0xE2F402, 0x13E
    .global gDataPtr_08E2F540
gDataPtr_08E2F540:
    .incbin "baserom.gba", 0xE2F540, 0x1C5
    .global gDataPtr_08E2F705
gDataPtr_08E2F705:
    .incbin "baserom.gba", 0xE2F705, 0x4
    .global gDataPtr_08E2F709
gDataPtr_08E2F709:
    .incbin "baserom.gba", 0xE2F709, 0x48C
    .global gDataPtr_08E2FB95
gDataPtr_08E2FB95:
    .incbin "baserom.gba", 0xE2FB95, 0x256
    .global gDataPtr_08E2FDEB
gDataPtr_08E2FDEB:
    .incbin "baserom.gba", 0xE2FDEB, 0x4
    .global gDataPtr_08E2FDEF
gDataPtr_08E2FDEF:
    .incbin "baserom.gba", 0xE2FDEF, 0x2EF
    .global gDataPtr_08E300DE
gDataPtr_08E300DE:
    .incbin "baserom.gba", 0xE300DE, 0x78C
    .global gDataPtr_08E3086A
gDataPtr_08E3086A:
    .incbin "baserom.gba", 0xE3086A, 0x1E2
    .global gDataPtr_08E30A4C
gDataPtr_08E30A4C:
    .incbin "baserom.gba", 0xE30A4C, 0x450
    .global gDataPtr_08E30E9C
gDataPtr_08E30E9C:
    .incbin "baserom.gba", 0xE30E9C, 0x244
    .global gDataPtr_08E310E0
gDataPtr_08E310E0:
    .incbin "baserom.gba", 0xE310E0, 0x1A7
    .global gDataPtr_08E31287
gDataPtr_08E31287:
    .incbin "baserom.gba", 0xE31287, 0x108
    .global gDataPtr_08E3138F
gDataPtr_08E3138F:
    .incbin "baserom.gba", 0xE3138F, 0xF38
    .global gDataPtr_08E322C7
gDataPtr_08E322C7:
    .incbin "baserom.gba", 0xE322C7, 0x145
    .global gDataPtr_08E3240C
gDataPtr_08E3240C:
    .incbin "baserom.gba", 0xE3240C, 0x181
    .global gDataPtr_08E3258D
gDataPtr_08E3258D:
    .incbin "baserom.gba", 0xE3258D, 0x38B
    .global gDataPtr_08E32918
gDataPtr_08E32918:
    .incbin "baserom.gba", 0xE32918, 0xD7
    .global gDataPtr_08E329EF
gDataPtr_08E329EF:
    .incbin "baserom.gba", 0xE329EF, 0xC9F
    .global gDataPtr_08E3368E
gDataPtr_08E3368E:
    .incbin "baserom.gba", 0xE3368E, 0x4
    .global gDataPtr_08E33692
gDataPtr_08E33692:
    .incbin "baserom.gba", 0xE33692, 0x1AE
    .global gDataPtr_08E33840
gDataPtr_08E33840:
    .incbin "baserom.gba", 0xE33840, 0x4
    .global gDataPtr_08E33844
gDataPtr_08E33844:
    .incbin "baserom.gba", 0xE33844, 0x9C7
    .global gDataPtr_08E3420B
gDataPtr_08E3420B:
    .incbin "baserom.gba", 0xE3420B, 0x4
    .global gDataPtr_08E3420F
gDataPtr_08E3420F:
    .incbin "baserom.gba", 0xE3420F, 0x1CE
    .global gDataPtr_08E343DD
gDataPtr_08E343DD:
    .incbin "baserom.gba", 0xE343DD, 0x4
    .global gDataPtr_08E343E1
gDataPtr_08E343E1:
    .incbin "baserom.gba", 0xE343E1, 0x409
    .global gDataPtr_08E347EA
gDataPtr_08E347EA:
    .incbin "baserom.gba", 0xE347EA, 0x1F2
    .global gDataPtr_08E349DC
gDataPtr_08E349DC:
    .4byte gDataPtr_08E19368
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E349E8
gDataPtr_08E349E8:
    .4byte gDataPtr_08E19994
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E349F4
gDataPtr_08E349F4:
    .4byte gDataPtr_08E19BFA
    .4byte gDataPtr_08E34A0C
    .4byte gDataPtr_08E34A84
    .global gDataPtr_08E34A00
gDataPtr_08E34A00:
    .4byte gDataPtr_08E19BFE
    .4byte gDataPtr_08E34A0C
    .4byte gDataPtr_08E34A90
    .global gDataPtr_08E34A0C
gDataPtr_08E34A0C:
    .4byte gDataPtr_08E19C02
    .4byte gDataPtr_08E34A18
    .4byte gNullScript
    .global gDataPtr_08E34A18
gDataPtr_08E34A18:
    .4byte gDataPtr_08E19C33
    .4byte gDataPtr_08E34A24
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E34A24
gDataPtr_08E34A24:
    .4byte gDataPtr_08E1A51A
    .4byte gDataPtr_08E34A30
    .4byte gNullScript
    .global gDataPtr_08E34A30
gDataPtr_08E34A30:
    .4byte gDataPtr_08E1A95A
    .4byte gDataPtr_08E34A48
    .4byte gDataPtr_08E34A3C
    .global gDataPtr_08E34A3C
gDataPtr_08E34A3C:
    .4byte gDataPtr_08E1A9AF
    .4byte gDataPtr_08E34A30
    .4byte gNullScript
    .global gDataPtr_08E34A48
gDataPtr_08E34A48:
    .4byte gDataPtr_08E1ABD8
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34A54
gDataPtr_08E34A54:
    .4byte gDataPtr_08E1B574
    .4byte gDataPtr_08E34A60
    .4byte gNullScript
    .global gDataPtr_08E34A60
gDataPtr_08E34A60:
    .4byte gDataPtr_08E1BB63
    .4byte gDataPtr_08E34A78
    .4byte gDataPtr_08E34A6C
    .global gDataPtr_08E34A6C
gDataPtr_08E34A6C:
    .4byte gDataPtr_08E1BBB8
    .4byte gDataPtr_08E34A60
    .4byte gNullScript
    .global gDataPtr_08E34A78
gDataPtr_08E34A78:
    .4byte gDataPtr_08E1BDD2
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34A84
gDataPtr_08E34A84:
    .4byte gDataPtr_08E1C0AF
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34A90
gDataPtr_08E34A90:
    .4byte gDataPtr_08E1C759
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34A9C
gDataPtr_08E34A9C:
    .4byte gDataPtr_08E1C97C
    .4byte gDataPtr_08E34AB4
    .4byte gDataPtr_08E34AFC
    .global gDataPtr_08E34AA8
gDataPtr_08E34AA8:
    .4byte gDataPtr_08E1C980
    .4byte gDataPtr_08E34AB4
    .4byte gDataPtr_08E34B08
    .global gDataPtr_08E34AB4
gDataPtr_08E34AB4:
    .4byte gDataPtr_08E1C984
    .4byte gDataPtr_08E34AC0
    .4byte gNullScript
    .global gDataPtr_08E34AC0
gDataPtr_08E34AC0:
    .4byte gDataPtr_08E1CB96
    .4byte gDataPtr_08E34ACC
    .4byte gNullScript
    .global gDataPtr_08E34ACC
gDataPtr_08E34ACC:
    .4byte gDataPtr_08E1CB9E
    .4byte gDataPtr_08E34AD8
    .4byte gNullScript
    .global gDataPtr_08E34AD8
gDataPtr_08E34AD8:
    .4byte gDataPtr_08E1E21E
    .4byte gDataPtr_08E34AF0
    .4byte gDataPtr_08E34AE4
    .global gDataPtr_08E34AE4
gDataPtr_08E34AE4:
    .4byte gDataPtr_08E1E2B8
    .4byte gDataPtr_08E34AD8
    .4byte gNullScript
    .global gDataPtr_08E34AF0
gDataPtr_08E34AF0:
    .4byte gDataPtr_08E1E708
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34AFC
gDataPtr_08E34AFC:
    .4byte gDataPtr_08E1EA94
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34B08
gDataPtr_08E34B08:
    .4byte gDataPtr_08E1F105
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34B14
gDataPtr_08E34B14:
    .4byte gDataPtr_08E1F36B
    .4byte gDataPtr_08E34B2C
    .4byte gDataPtr_08E34B38
    .global gDataPtr_08E34B20
gDataPtr_08E34B20:
    .4byte gDataPtr_08E1F36F
    .4byte gDataPtr_08E34B2C
    .4byte gDataPtr_08E34B44
    .global gDataPtr_08E34B2C
gDataPtr_08E34B2C:
    .4byte gDataPtr_08E1F373
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34B38
gDataPtr_08E34B38:
    .4byte gDataPtr_08E1FFFA
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34B44
gDataPtr_08E34B44:
    .4byte gDataPtr_08E2064B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34B50
gDataPtr_08E34B50:
    .4byte gDataPtr_08E208A1
    .4byte gDataPtr_08E34B5C
    .4byte gDataPtr_08E34BB0
    .global gDataPtr_08E34B5C
gDataPtr_08E34B5C:
    .4byte gDataPtr_08E208A5
    .4byte gDataPtr_08E34B68
    .4byte gNullScript
    .global gDataPtr_08E34B68
gDataPtr_08E34B68:
    .4byte gDataPtr_08E20E13
    .4byte gDataPtr_08E34B74
    .4byte gNullScript
    .global gDataPtr_08E34B74
gDataPtr_08E34B74:
    .4byte gDataPtr_08E20E1B
    .4byte gDataPtr_08E34B80
    .4byte gDataPtr_08E34B8C
    .global gDataPtr_08E34B80
gDataPtr_08E34B80:
    .4byte gDataPtr_08E216D3
    .4byte gDataPtr_08E34B98
    .4byte gNullScript
    .global gDataPtr_08E34B8C
gDataPtr_08E34B8C:
    .4byte gDataPtr_08E21979
    .4byte gDataPtr_08E34B98
    .4byte gNullScript
    .global gDataPtr_08E34B98
gDataPtr_08E34B98:
    .4byte gDataPtr_08E21A84
    .4byte gDataPtr_08E34BA4
    .4byte gNullScript
    .global gDataPtr_08E34BA4
gDataPtr_08E34BA4:
    .4byte gDataPtr_08E22162
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34BB0
gDataPtr_08E34BB0:
    .4byte gDataPtr_08E23A0F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34BBC
gDataPtr_08E34BBC:
    .4byte gDataPtr_08E23C9E
    .4byte gDataPtr_08E34BD4
    .4byte gDataPtr_08E34BE0
    .global gDataPtr_08E34BC8
gDataPtr_08E34BC8:
    .4byte gDataPtr_08E23CA2
    .4byte gDataPtr_08E34BD4
    .4byte gDataPtr_08E34BEC
    .global gDataPtr_08E34BD4
gDataPtr_08E34BD4:
    .4byte gDataPtr_08E23CA6
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34BE0
gDataPtr_08E34BE0:
    .4byte gDataPtr_08E24974
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34BEC
gDataPtr_08E34BEC:
    .4byte gDataPtr_08E2518C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34BF8
gDataPtr_08E34BF8:
    .4byte gDataPtr_08E253DA
    .4byte gDataPtr_08E34C10
    .4byte gDataPtr_08E34C1C
    .global gDataPtr_08E34C04
gDataPtr_08E34C04:
    .4byte gDataPtr_08E253DE
    .4byte gDataPtr_08E34C10
    .4byte gDataPtr_08E34C28
    .global gDataPtr_08E34C10
gDataPtr_08E34C10:
    .4byte gDataPtr_08E253E2
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34C1C
gDataPtr_08E34C1C:
    .4byte gDataPtr_08E25AB4
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34C28
gDataPtr_08E34C28:
    .4byte gDataPtr_08E26259
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34C34
gDataPtr_08E34C34:
    .4byte gDataPtr_08E264AE
    .4byte gDataPtr_08E34C4C
    .4byte gDataPtr_08E34CB8
    .global gDataPtr_08E34C40
gDataPtr_08E34C40:
    .4byte gDataPtr_08E264B2
    .4byte gDataPtr_08E34C58
    .4byte gDataPtr_08E34CC4
    .global gDataPtr_08E34C4C
gDataPtr_08E34C4C:
    .4byte gDataPtr_08E264B6
    .4byte gDataPtr_08E34C7C
    .4byte gDataPtr_08E34C64
    .global gDataPtr_08E34C58
gDataPtr_08E34C58:
    .4byte gDataPtr_08E264BA
    .4byte gDataPtr_08E34C7C
    .4byte gDataPtr_08E34C70
    .global gDataPtr_08E34C64
gDataPtr_08E34C64:
    .4byte gDataPtr_08E264BE
    .4byte gDataPtr_08E34CD0
    .4byte gDataPtr_08E34CE8
    .global gDataPtr_08E34C70
gDataPtr_08E34C70:
    .4byte gDataPtr_08E264C2
    .4byte gDataPtr_08E34CDC
    .4byte gDataPtr_08E34CE8
    .global gDataPtr_08E34C7C
gDataPtr_08E34C7C:
    .4byte gDataPtr_08E264C6
    .4byte gDataPtr_08E34C94
    .4byte gDataPtr_08E34C88
    .global gDataPtr_08E34C88
gDataPtr_08E34C88:
    .4byte gDataPtr_08E26B83
    .4byte gDataPtr_08E34C94
    .4byte gDataPtr_08E34C88
    .global gDataPtr_08E34C94
gDataPtr_08E34C94:
    .4byte gDataPtr_08E26D36
    .4byte gDataPtr_08E34CA0
    .4byte gDataPtr_08E34CAC
    .global gDataPtr_08E34CA0
gDataPtr_08E34CA0:
    .4byte gDataPtr_08E270F4
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34CAC
gDataPtr_08E34CAC:
    .4byte gDataPtr_08E27D04
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34CB8
gDataPtr_08E34CB8:
    .4byte gDataPtr_08E28C7D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34CC4
gDataPtr_08E34CC4:
    .4byte gDataPtr_08E28E43
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34CD0
gDataPtr_08E34CD0:
    .4byte gDataPtr_08E2929A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34CDC
gDataPtr_08E34CDC:
    .4byte gDataPtr_08E2948F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34CE8
gDataPtr_08E34CE8:
    .4byte gDataPtr_08E29958
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34CF4
gDataPtr_08E34CF4:
    .4byte gDataPtr_08E2AEC2
    .4byte gDataPtr_08E34D0C
    .4byte gDataPtr_08E34D00
    .global gDataPtr_08E34D00
gDataPtr_08E34D00:
    .4byte gDataPtr_08E2B6D2
    .4byte gDataPtr_08F0404C
    .4byte gNullScript
    .global gDataPtr_08E34D0C
gDataPtr_08E34D0C:
    .4byte gDataPtr_08E2B6DF
    .4byte gDataPtr_08E34D18
    .4byte gDataPtr_08E34D24
    .global gDataPtr_08E34D18
gDataPtr_08E34D18:
    .4byte gDataPtr_08E2C152
    .4byte gDataPtr_08E34D30
    .4byte gNullScript
    .global gDataPtr_08E34D24
gDataPtr_08E34D24:
    .4byte gDataPtr_08E2C326
    .4byte gDataPtr_08E34D30
    .4byte gNullScript
    .global gDataPtr_08E34D30
gDataPtr_08E34D30:
    .4byte gDataPtr_08E2C5EA
    .4byte gDataPtr_08E34D3C
    .4byte gDataPtr_08E34D48
    .global gDataPtr_08E34D3C
gDataPtr_08E34D3C:
    .4byte gDataPtr_08E2CC82
    .4byte gDataPtr_08E34D54
    .4byte gNullScript
    .global gDataPtr_08E34D48
gDataPtr_08E34D48:
    .4byte gDataPtr_08E2CFD1
    .4byte gDataPtr_08E34D54
    .4byte gNullScript
    .global gDataPtr_08E34D54
gDataPtr_08E34D54:
    .4byte gDataPtr_08E2D555
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34D60
gDataPtr_08E34D60:
    .4byte gDataPtr_08E2E218
    .4byte gDataPtr_08E34D84
    .4byte gDataPtr_08E34DA8
    .global gDataPtr_08E34D6C
gDataPtr_08E34D6C:
    .4byte gDataPtr_08E2E21C
    .4byte gDataPtr_08E34D60
    .4byte gDataPtr_08E34DB4
    .global gDataPtr_08E34D78
gDataPtr_08E34D78:
    .4byte gDataPtr_08E2E220
    .4byte gDataPtr_08E34D90
    .4byte gDataPtr_08E34DC0
    .global gDataPtr_08E34D84
gDataPtr_08E34D84:
    .4byte gDataPtr_08E2E224
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34D90
gDataPtr_08E34D90:
    .4byte gDataPtr_08E2E427
    .4byte gDataPtr_08E34D9C
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E34D9C
gDataPtr_08E34D9C:
    .4byte gDataPtr_08E2E75C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34DA8
gDataPtr_08E34DA8:
    .4byte gDataPtr_08E2E924
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34DB4
gDataPtr_08E34DB4:
    .4byte gDataPtr_08E2EEEC
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34DC0
gDataPtr_08E34DC0:
    .4byte gDataPtr_08E2F02A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34DCC
gDataPtr_08E34DCC:
    .4byte gDataPtr_08E2F14B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34DD8
gDataPtr_08E34DD8:
    .4byte gDataPtr_08E2F24A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34DE4
gDataPtr_08E34DE4:
    .4byte gDataPtr_08E2F402
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34DF0
gDataPtr_08E34DF0:
    .4byte gDataPtr_08E2F540
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34DFC
gDataPtr_08E34DFC:
    .4byte gDataPtr_08E2F705
    .4byte gDataPtr_08E34E08
    .4byte gDataPtr_08E34E14
    .global gDataPtr_08E34E08
gDataPtr_08E34E08:
    .4byte gDataPtr_08E2F709
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34E14
gDataPtr_08E34E14:
    .4byte gDataPtr_08E2FB95
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34E20
gDataPtr_08E34E20:
    .4byte gDataPtr_08E2FDEB
    .4byte gDataPtr_08E34E2C
    .4byte gDataPtr_08E34E44
    .global gDataPtr_08E34E2C
gDataPtr_08E34E2C:
    .4byte gDataPtr_08E2FDEF
    .4byte gDataPtr_08E34E38
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E34E38
gDataPtr_08E34E38:
    .4byte gDataPtr_08E300DE
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34E44
gDataPtr_08E34E44:
    .4byte gDataPtr_08E3086A
    .4byte gDataPtr_08E34E50
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E34E50
gDataPtr_08E34E50:
    .4byte gDataPtr_08E30A4C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34E5C
gDataPtr_08E34E5C:
    .4byte gDataPtr_08E30E9C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34E68
gDataPtr_08E34E68:
    .4byte gDataPtr_08E310E0
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34E74
gDataPtr_08E34E74:
    .4byte gDataPtr_08E31287
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34E80
gDataPtr_08E34E80:
    .4byte gDataPtr_08E3138F
    .4byte gDataPtr_08E34E8C
    .4byte gDataPtr_08E34E98
    .global gDataPtr_08E34E8C
gDataPtr_08E34E8C:
    .4byte gDataPtr_08E322C7
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34E98
gDataPtr_08E34E98:
    .4byte gDataPtr_08E3240C
    .4byte gDataPtr_08E34E8C
    .4byte gDataPtr_08E34E98
    .global gDataPtr_08E34EA4
gDataPtr_08E34EA4:
    .4byte gDataPtr_08E3258D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34EB0
gDataPtr_08E34EB0:
    .4byte gDataPtr_08E32918
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34EBC
gDataPtr_08E34EBC:
    .4byte gDataPtr_08E329EF
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34EC8
gDataPtr_08E34EC8:
    .4byte gDataPtr_08E3368E
    .4byte gDataPtr_08E34ED4
    .4byte gDataPtr_08E34EE0
    .global gDataPtr_08E34ED4
gDataPtr_08E34ED4:
    .4byte gDataPtr_08E33692
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34EE0
gDataPtr_08E34EE0:
    .4byte gDataPtr_08E33840
    .4byte gDataPtr_08E34EEC
    .4byte gDataPtr_08E34EF8
    .global gDataPtr_08E34EEC
gDataPtr_08E34EEC:
    .4byte gDataPtr_08E33844
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34EF8
gDataPtr_08E34EF8:
    .4byte gDataPtr_08E3420B
    .4byte gDataPtr_08E34F04
    .4byte gDataPtr_08E34F10
    .global gDataPtr_08E34F04
gDataPtr_08E34F04:
    .4byte gDataPtr_08E3420F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34F10
gDataPtr_08E34F10:
    .4byte gDataPtr_08E343DD
    .4byte gDataPtr_08E34F1C
    .4byte gDataPtr_08E34F28
    .global gDataPtr_08E34F1C
gDataPtr_08E34F1C:
    .4byte gDataPtr_08E343E1
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34F28
gDataPtr_08E34F28:
    .4byte gDataPtr_08E347EA
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E34F34
gDataPtr_08E34F34:
    .incbin "baserom.gba", 0xE34F34, 0x97F
    .global gDataPtr_08E358B3
gDataPtr_08E358B3:
    .incbin "baserom.gba", 0xE358B3, 0x19B3
    .global gDataPtr_08E37266
gDataPtr_08E37266:
    .incbin "baserom.gba", 0xE37266, 0x104
    .global gDataPtr_08E3736A
gDataPtr_08E3736A:
    .incbin "baserom.gba", 0xE3736A, 0x450
    .global gDataPtr_08E377BA
gDataPtr_08E377BA:
    .incbin "baserom.gba", 0xE377BA, 0x914
    .global gDataPtr_08E380CE
gDataPtr_08E380CE:
    .incbin "baserom.gba", 0xE380CE, 0x1D7
    .global gDataPtr_08E382A5
gDataPtr_08E382A5:
    .incbin "baserom.gba", 0xE382A5, 0x227
    .global gDataPtr_08E384CC
gDataPtr_08E384CC:
    .incbin "baserom.gba", 0xE384CC, 0xE
    .global gDataPtr_08E384DA
gDataPtr_08E384DA:
    .incbin "baserom.gba", 0xE384DA, 0x1D2
    .global gDataPtr_08E386AC
gDataPtr_08E386AC:
    .incbin "baserom.gba", 0xE386AC, 0x4C9
    .global gDataPtr_08E38B75
gDataPtr_08E38B75:
    .incbin "baserom.gba", 0xE38B75, 0x1F3
    .global gDataPtr_08E38D68
gDataPtr_08E38D68:
    .incbin "baserom.gba", 0xE38D68, 0x4
    .global gDataPtr_08E38D6C
gDataPtr_08E38D6C:
    .incbin "baserom.gba", 0xE38D6C, 0xE6
    .global gDataPtr_08E38E52
gDataPtr_08E38E52:
    .incbin "baserom.gba", 0xE38E52, 0x10F
    .global gDataPtr_08E38F61
gDataPtr_08E38F61:
    .incbin "baserom.gba", 0xE38F61, 0x112
    .global gDataPtr_08E39073
gDataPtr_08E39073:
    .incbin "baserom.gba", 0xE39073, 0x227
    .global gDataPtr_08E3929A
gDataPtr_08E3929A:
    .incbin "baserom.gba", 0xE3929A, 0x4
    .global gDataPtr_08E3929E
gDataPtr_08E3929E:
    .incbin "baserom.gba", 0xE3929E, 0x108
    .global gDataPtr_08E393A6
gDataPtr_08E393A6:
    .incbin "baserom.gba", 0xE393A6, 0x214
    .global gDataPtr_08E395BA
gDataPtr_08E395BA:
    .incbin "baserom.gba", 0xE395BA, 0xB3
    .global gDataPtr_08E3966D
gDataPtr_08E3966D:
    .incbin "baserom.gba", 0xE3966D, 0x192
    .global gDataPtr_08E397FF
gDataPtr_08E397FF:
    .incbin "baserom.gba", 0xE397FF, 0x1DF
    .global gDataPtr_08E399DE
gDataPtr_08E399DE:
    .incbin "baserom.gba", 0xE399DE, 0x12A
    .global gDataPtr_08E39B08
gDataPtr_08E39B08:
    .incbin "baserom.gba", 0xE39B08, 0x4
    .global gDataPtr_08E39B0C
gDataPtr_08E39B0C:
    .incbin "baserom.gba", 0xE39B0C, 0x5
    .global gDataPtr_08E39B11
gDataPtr_08E39B11:
    .incbin "baserom.gba", 0xE39B11, 0x5
    .global gDataPtr_08E39B16
gDataPtr_08E39B16:
    .incbin "baserom.gba", 0xE39B16, 0x71
    .global gDataPtr_08E39B87
gDataPtr_08E39B87:
    .incbin "baserom.gba", 0xE39B87, 0x4
    .global gDataPtr_08E39B8B
gDataPtr_08E39B8B:
    .incbin "baserom.gba", 0xE39B8B, 0xD
    .global gDataPtr_08E39B98
gDataPtr_08E39B98:
    .incbin "baserom.gba", 0xE39B98, 0x1C5
    .global gDataPtr_08E39D5D
gDataPtr_08E39D5D:
    .incbin "baserom.gba", 0xE39D5D, 0x1CB
    .global gDataPtr_08E39F28
gDataPtr_08E39F28:
    .incbin "baserom.gba", 0xE39F28, 0x4
    .global gDataPtr_08E39F2C
gDataPtr_08E39F2C:
    .incbin "baserom.gba", 0xE39F2C, 0x4
    .global gDataPtr_08E39F30
gDataPtr_08E39F30:
    .incbin "baserom.gba", 0xE39F30, 0x1FB
    .global gDataPtr_08E3A12B
gDataPtr_08E3A12B:
    .incbin "baserom.gba", 0xE3A12B, 0x155
    .global gDataPtr_08E3A280
gDataPtr_08E3A280:
    .incbin "baserom.gba", 0xE3A280, 0x1A5
    .global gDataPtr_08E3A425
gDataPtr_08E3A425:
    .incbin "baserom.gba", 0xE3A425, 0xA6
    .global gDataPtr_08E3A4CB
gDataPtr_08E3A4CB:
    .incbin "baserom.gba", 0xE3A4CB, 0x1BF
    .global gDataPtr_08E3A68A
gDataPtr_08E3A68A:
    .incbin "baserom.gba", 0xE3A68A, 0x4
    .global gDataPtr_08E3A68E
gDataPtr_08E3A68E:
    .incbin "baserom.gba", 0xE3A68E, 0x4E
    .global gDataPtr_08E3A6DC
gDataPtr_08E3A6DC:
    .incbin "baserom.gba", 0xE3A6DC, 0xC3
    .global gDataPtr_08E3A79F
gDataPtr_08E3A79F:
    .incbin "baserom.gba", 0xE3A79F, 0x1E1
    .global gDataPtr_08E3A980
gDataPtr_08E3A980:
    .incbin "baserom.gba", 0xE3A980, 0x1B7
    .global gDataPtr_08E3AB37
gDataPtr_08E3AB37:
    .incbin "baserom.gba", 0xE3AB37, 0x4
    .global gDataPtr_08E3AB3B
gDataPtr_08E3AB3B:
    .incbin "baserom.gba", 0xE3AB3B, 0xAF
    .global gDataPtr_08E3ABEA
gDataPtr_08E3ABEA:
    .incbin "baserom.gba", 0xE3ABEA, 0xAC
    .global gDataPtr_08E3AC96
gDataPtr_08E3AC96:
    .incbin "baserom.gba", 0xE3AC96, 0x104
    .global gDataPtr_08E3AD9A
gDataPtr_08E3AD9A:
    .incbin "baserom.gba", 0xE3AD9A, 0x32F
    .global gDataPtr_08E3B0C9
gDataPtr_08E3B0C9:
    .incbin "baserom.gba", 0xE3B0C9, 0x7F0
    .global gDataPtr_08E3B8B9
gDataPtr_08E3B8B9:
    .incbin "baserom.gba", 0xE3B8B9, 0x50
    .global gDataPtr_08E3B909
gDataPtr_08E3B909:
    .incbin "baserom.gba", 0xE3B909, 0x5FB
    .global gDataPtr_08E3BF04
gDataPtr_08E3BF04:
    .incbin "baserom.gba", 0xE3BF04, 0x335
    .global gDataPtr_08E3C239
gDataPtr_08E3C239:
    .incbin "baserom.gba", 0xE3C239, 0x1FB
    .global gDataPtr_08E3C434
gDataPtr_08E3C434:
    .incbin "baserom.gba", 0xE3C434, 0xC64
    .global gDataPtr_08E3D098
gDataPtr_08E3D098:
    .incbin "baserom.gba", 0xE3D098, 0x37D
    .global gDataPtr_08E3D415
gDataPtr_08E3D415:
    .incbin "baserom.gba", 0xE3D415, 0x881
    .global gDataPtr_08E3DC96
gDataPtr_08E3DC96:
    .incbin "baserom.gba", 0xE3DC96, 0xFAD
    .global gDataPtr_08E3EC43
gDataPtr_08E3EC43:
    .incbin "baserom.gba", 0xE3EC43, 0x2429
    .global gDataPtr_08E4106C
gDataPtr_08E4106C:
    .incbin "baserom.gba", 0xE4106C, 0x2CB
    .global gDataPtr_08E41337
gDataPtr_08E41337:
    .incbin "baserom.gba", 0xE41337, 0x326
    .global gDataPtr_08E4165D
gDataPtr_08E4165D:
    .incbin "baserom.gba", 0xE4165D, 0x1013
    .global gDataPtr_08E42670
gDataPtr_08E42670:
    .4byte gDataPtr_08E34F34
    .4byte gDataPtr_08E4267C
    .4byte gNullScript
    .global gDataPtr_08E4267C
gDataPtr_08E4267C:
    .4byte gDataPtr_08E358B3
    .4byte gDataPtr_08E42688
    .4byte gNullScript
    .global gDataPtr_08E42688
gDataPtr_08E42688:
    .4byte gDataPtr_08E37266
    .4byte gDataPtr_08E42694
    .4byte gDataPtr_08E426D0
    .global gDataPtr_08E42694
gDataPtr_08E42694:
    .4byte gDataPtr_08E3736A
    .4byte gDataPtr_08E426A0
    .4byte gNullScript
    .global gDataPtr_08E426A0
gDataPtr_08E426A0:
    .4byte gDataPtr_08E377BA
    .4byte gDataPtr_08E426AC
    .4byte gDataPtr_08E426B8
    .global gDataPtr_08E426AC
gDataPtr_08E426AC:
    .4byte gDataPtr_08E380CE
    .4byte gDataPtr_08E426C4
    .4byte gNullScript
    .global gDataPtr_08E426B8
gDataPtr_08E426B8:
    .4byte gDataPtr_08E382A5
    .4byte gDataPtr_08E426C4
    .4byte gNullScript
    .global gDataPtr_08E426C4
gDataPtr_08E426C4:
    .4byte gDataPtr_08E384CC
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E426D0
gDataPtr_08E426D0:
    .4byte gDataPtr_08E384DA
    .4byte gDataPtr_08E42688
    .4byte gNullScript
    .global gDataPtr_08E426DC
gDataPtr_08E426DC:
    .4byte gDataPtr_08E386AC
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E426E8
gDataPtr_08E426E8:
    .4byte gDataPtr_08E38B75
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E426F4
gDataPtr_08E426F4:
    .4byte gDataPtr_08E38D68
    .4byte gDataPtr_08E42700
    .4byte gDataPtr_08E42718
    .global gDataPtr_08E42700
gDataPtr_08E42700:
    .4byte gDataPtr_08E38D6C
    .4byte gDataPtr_08E4270C
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E4270C
gDataPtr_08E4270C:
    .4byte gDataPtr_08E38E52
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E42718
gDataPtr_08E42718:
    .4byte gDataPtr_08E38F61
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E42724
gDataPtr_08E42724:
    .4byte gDataPtr_08E39073
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E42730
gDataPtr_08E42730:
    .4byte gDataPtr_08E3929A
    .4byte gDataPtr_08E4273C
    .4byte gDataPtr_08E42754
    .global gDataPtr_08E4273C
gDataPtr_08E4273C:
    .4byte gDataPtr_08E3929E
    .4byte gDataPtr_08E42748
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E42748
gDataPtr_08E42748:
    .4byte gDataPtr_08E393A6
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E42754
gDataPtr_08E42754:
    .4byte gDataPtr_08E395BA
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E42760
gDataPtr_08E42760:
    .4byte gDataPtr_08E3966D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4276C
gDataPtr_08E4276C:
    .4byte gDataPtr_08E397FF
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E42778
gDataPtr_08E42778:
    .4byte gDataPtr_08E399DE
    .4byte gDataPtr_08E42784
    .4byte gDataPtr_08E427B4
    .global gDataPtr_08E42784
gDataPtr_08E42784:
    .4byte gDataPtr_08E39B08
    .4byte gDataPtr_08E42790
    .4byte gDataPtr_08E4279C
    .global gDataPtr_08E42790
gDataPtr_08E42790:
    .4byte gDataPtr_08E39B0C
    .4byte gDataPtr_08E427A8
    .4byte gNullScript
    .global gDataPtr_08E4279C
gDataPtr_08E4279C:
    .4byte gDataPtr_08E39B11
    .4byte gDataPtr_08E427A8
    .4byte gNullScript
    .global gDataPtr_08E427A8
gDataPtr_08E427A8:
    .4byte gDataPtr_08E39B16
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E427B4
gDataPtr_08E427B4:
    .4byte gDataPtr_08E39B87
    .4byte gDataPtr_08E427C0
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E427C0
gDataPtr_08E427C0:
    .4byte gDataPtr_08E39B8B
    .4byte gDataPtr_08F0404C
    .4byte gNullScript
    .global gDataPtr_08E427CC
gDataPtr_08E427CC:
    .4byte gDataPtr_08E39B98
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E427D8
gDataPtr_08E427D8:
    .4byte gDataPtr_08E39D5D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E427E4
gDataPtr_08E427E4:
    .4byte gDataPtr_08E39F28
    .4byte gDataPtr_08E42808
    .4byte gDataPtr_08E427F0
    .global gDataPtr_08E427F0
gDataPtr_08E427F0:
    .4byte gDataPtr_08E39F2C
    .4byte gDataPtr_08E427FC
    .4byte gDataPtr_08E42808
    .global gDataPtr_08E427FC
gDataPtr_08E427FC:
    .4byte gDataPtr_08E39F30
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E42808
gDataPtr_08E42808:
    .4byte gDataPtr_08E3A12B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E42814
gDataPtr_08E42814:
    .4byte gDataPtr_08E3A280
    .4byte gDataPtr_08E42820
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E42820
gDataPtr_08E42820:
    .4byte gDataPtr_08E3A425
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4282C
gDataPtr_08E4282C:
    .4byte gDataPtr_08E3A4CB
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E42838
gDataPtr_08E42838:
    .4byte gDataPtr_08E3A68A
    .4byte gDataPtr_08E42844
    .4byte gDataPtr_08E4285C
    .global gDataPtr_08E42844
gDataPtr_08E42844:
    .4byte gDataPtr_08E3A68E
    .4byte gDataPtr_08E42850
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E42850
gDataPtr_08E42850:
    .4byte gDataPtr_08E3A6DC
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4285C
gDataPtr_08E4285C:
    .4byte gDataPtr_08E3A79F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E42868
gDataPtr_08E42868:
    .4byte gDataPtr_08E3A980
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E42874
gDataPtr_08E42874:
    .4byte gDataPtr_08E3AB37
    .4byte gDataPtr_08E42880
    .4byte gDataPtr_08E42898
    .global gDataPtr_08E42880
gDataPtr_08E42880:
    .4byte gDataPtr_08E3AB3B
    .4byte gDataPtr_08E4288C
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E4288C
gDataPtr_08E4288C:
    .4byte gDataPtr_08E3ABEA
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E42898
gDataPtr_08E42898:
    .4byte gDataPtr_08E3AC96
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E428A4
gDataPtr_08E428A4:
    .4byte gDataPtr_08E3AD9A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E428B0
gDataPtr_08E428B0:
    .4byte gDataPtr_08E3B0C9
    .4byte gDataPtr_08E428BC
    .4byte gNullScript
    .global gDataPtr_08E428BC
gDataPtr_08E428BC:
    .4byte gDataPtr_08E3B8B9
    .4byte gDataPtr_08E428D4
    .4byte gDataPtr_08E428C8
    .global gDataPtr_08E428C8
gDataPtr_08E428C8:
    .4byte gDataPtr_08E3B909
    .4byte gDataPtr_08E428BC
    .4byte gNullScript
    .global gDataPtr_08E428D4
gDataPtr_08E428D4:
    .4byte gDataPtr_08E3BF04
    .4byte gDataPtr_08E428E0
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E428E0
gDataPtr_08E428E0:
    .4byte gDataPtr_08E3C239
    .4byte gDataPtr_08E428EC
    .4byte gNullScript
    .global gDataPtr_08E428EC
gDataPtr_08E428EC:
    .4byte gDataPtr_08E3C434
    .4byte gDataPtr_08E428F8
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E428F8
gDataPtr_08E428F8:
    .4byte gDataPtr_08E3D098
    .4byte gDataPtr_08E42904
    .4byte gNullScript
    .global gDataPtr_08E42904
gDataPtr_08E42904:
    .4byte gDataPtr_08E3D415
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E42910
gDataPtr_08E42910:
    .4byte gDataPtr_08E3DC96
    .4byte gDataPtr_08E4291C
    .4byte gNullScript
    .global gDataPtr_08E4291C
gDataPtr_08E4291C:
    .4byte gDataPtr_08E3EC43
    .4byte gDataPtr_08E42928
    .4byte gDataPtr_08E42934
    .global gDataPtr_08E42928
gDataPtr_08E42928:
    .4byte gDataPtr_08E4106C
    .4byte gDataPtr_08E42940
    .4byte gNullScript
    .global gDataPtr_08E42934
gDataPtr_08E42934:
    .4byte gDataPtr_08E41337
    .4byte gDataPtr_08E42928
    .4byte gDataPtr_08E42934
    .global gDataPtr_08E42940
gDataPtr_08E42940:
    .4byte gDataPtr_08E4165D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4294C
gDataPtr_08E4294C:
    .incbin "baserom.gba", 0xE4294C, 0x11A
    .global gDataPtr_08E42A66
gDataPtr_08E42A66:
    .incbin "baserom.gba", 0xE42A66, 0x4
    .global gDataPtr_08E42A6A
gDataPtr_08E42A6A:
    .incbin "baserom.gba", 0xE42A6A, 0x122
    .global gDataPtr_08E42B8C
gDataPtr_08E42B8C:
    .incbin "baserom.gba", 0xE42B8C, 0x115
    .global gDataPtr_08E42CA1
gDataPtr_08E42CA1:
    .incbin "baserom.gba", 0xE42CA1, 0xBC
    .global gDataPtr_08E42D5D
gDataPtr_08E42D5D:
    .incbin "baserom.gba", 0xE42D5D, 0x31E
    .global gDataPtr_08E4307B
gDataPtr_08E4307B:
    .incbin "baserom.gba", 0xE4307B, 0x4
    .global gDataPtr_08E4307F
gDataPtr_08E4307F:
    .incbin "baserom.gba", 0xE4307F, 0xEF
    .global gDataPtr_08E4316E
gDataPtr_08E4316E:
    .incbin "baserom.gba", 0xE4316E, 0x8E
    .global gDataPtr_08E431FC
gDataPtr_08E431FC:
    .incbin "baserom.gba", 0xE431FC, 0xDD
    .global gDataPtr_08E432D9
gDataPtr_08E432D9:
    .incbin "baserom.gba", 0xE432D9, 0x1E7
    .global gDataPtr_08E434C0
gDataPtr_08E434C0:
    .incbin "baserom.gba", 0xE434C0, 0xF87
    .global gDataPtr_08E44447
gDataPtr_08E44447:
    .incbin "baserom.gba", 0xE44447, 0xF87
    .global gDataPtr_08E453CE
gDataPtr_08E453CE:
    .incbin "baserom.gba", 0xE453CE, 0x20
    .global gDataPtr_08E453EE
gDataPtr_08E453EE:
    .incbin "baserom.gba", 0xE453EE, 0x18
    .global gDataPtr_08E45406
gDataPtr_08E45406:
    .incbin "baserom.gba", 0xE45406, 0x2C6
    .global gDataPtr_08E456CC
gDataPtr_08E456CC:
    .incbin "baserom.gba", 0xE456CC, 0x4
    .global gDataPtr_08E456D0
gDataPtr_08E456D0:
    .incbin "baserom.gba", 0xE456D0, 0x5
    .global gDataPtr_08E456D5
gDataPtr_08E456D5:
    .incbin "baserom.gba", 0xE456D5, 0x5
    .global gDataPtr_08E456DA
gDataPtr_08E456DA:
    .incbin "baserom.gba", 0xE456DA, 0x12B
    .global gDataPtr_08E45805
gDataPtr_08E45805:
    .incbin "baserom.gba", 0xE45805, 0x4
    .global gDataPtr_08E45809
gDataPtr_08E45809:
    .incbin "baserom.gba", 0xE45809, 0xD
    .global gDataPtr_08E45816
gDataPtr_08E45816:
    .incbin "baserom.gba", 0xE45816, 0x189
    .global gDataPtr_08E4599F
gDataPtr_08E4599F:
    .incbin "baserom.gba", 0xE4599F, 0x1F5
    .global gDataPtr_08E45B94
gDataPtr_08E45B94:
    .incbin "baserom.gba", 0xE45B94, 0x4
    .global gDataPtr_08E45B98
gDataPtr_08E45B98:
    .incbin "baserom.gba", 0xE45B98, 0x4
    .global gDataPtr_08E45B9C
gDataPtr_08E45B9C:
    .incbin "baserom.gba", 0xE45B9C, 0x24E
    .global gDataPtr_08E45DEA
gDataPtr_08E45DEA:
    .incbin "baserom.gba", 0xE45DEA, 0x165
    .global gDataPtr_08E45F4F
gDataPtr_08E45F4F:
    .incbin "baserom.gba", 0xE45F4F, 0x280
    .global gDataPtr_08E461CF
gDataPtr_08E461CF:
    .incbin "baserom.gba", 0xE461CF, 0x121
    .global gDataPtr_08E462F0
gDataPtr_08E462F0:
    .incbin "baserom.gba", 0xE462F0, 0x110
    .global gDataPtr_08E46400
gDataPtr_08E46400:
    .incbin "baserom.gba", 0xE46400, 0x4
    .global gDataPtr_08E46404
gDataPtr_08E46404:
    .incbin "baserom.gba", 0xE46404, 0x146
    .global gDataPtr_08E4654A
gDataPtr_08E4654A:
    .incbin "baserom.gba", 0xE4654A, 0x105
    .global gDataPtr_08E4664F
gDataPtr_08E4664F:
    .incbin "baserom.gba", 0xE4664F, 0x102
    .global gDataPtr_08E46751
gDataPtr_08E46751:
    .incbin "baserom.gba", 0xE46751, 0x75
    .global gDataPtr_08E467C6
gDataPtr_08E467C6:
    .incbin "baserom.gba", 0xE467C6, 0x4
    .global gDataPtr_08E467CA
gDataPtr_08E467CA:
    .incbin "baserom.gba", 0xE467CA, 0x242
    .global gDataPtr_08E46A0C
gDataPtr_08E46A0C:
    .incbin "baserom.gba", 0xE46A0C, 0x1B2
    .global gDataPtr_08E46BBE
gDataPtr_08E46BBE:
    .incbin "baserom.gba", 0xE46BBE, 0x26F
    .global gDataPtr_08E46E2D
gDataPtr_08E46E2D:
    .incbin "baserom.gba", 0xE46E2D, 0x2C4
    .global gDataPtr_08E470F1
gDataPtr_08E470F1:
    .incbin "baserom.gba", 0xE470F1, 0x6EB
    .global gDataPtr_08E477DC
gDataPtr_08E477DC:
    .4byte gDataPtr_08E4294C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E477E8
gDataPtr_08E477E8:
    .4byte gDataPtr_08E42A66
    .4byte gDataPtr_08E477F4
    .4byte gDataPtr_08E4780C
    .global gDataPtr_08E477F4
gDataPtr_08E477F4:
    .4byte gDataPtr_08E42A6A
    .4byte gDataPtr_08E47800
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E47800
gDataPtr_08E47800:
    .4byte gDataPtr_08E42B8C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4780C
gDataPtr_08E4780C:
    .4byte gDataPtr_08E42CA1
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E47818
gDataPtr_08E47818:
    .4byte gDataPtr_08E42D5D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E47824
gDataPtr_08E47824:
    .4byte gDataPtr_08E4307B
    .4byte gDataPtr_08E47830
    .4byte gDataPtr_08E47848
    .global gDataPtr_08E47830
gDataPtr_08E47830:
    .4byte gDataPtr_08E4307F
    .4byte gDataPtr_08E4783C
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E4783C
gDataPtr_08E4783C:
    .4byte gDataPtr_08E4316E
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E47848
gDataPtr_08E47848:
    .4byte gDataPtr_08E431FC
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E47854
gDataPtr_08E47854:
    .4byte gDataPtr_08E432D9
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E47860
gDataPtr_08E47860:
    .4byte gDataPtr_08E434C0
    .4byte gDataPtr_08E47878
    .4byte gNullScript
    .global gDataPtr_08E4786C
gDataPtr_08E4786C:
    .4byte gDataPtr_08E44447
    .4byte gDataPtr_08E47884
    .4byte gNullScript
    .global gDataPtr_08E47878
gDataPtr_08E47878:
    .4byte gDataPtr_08E453CE
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E47884
gDataPtr_08E47884:
    .4byte gDataPtr_08E453EE
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E47890
gDataPtr_08E47890:
    .4byte gDataPtr_08E45406
    .4byte gDataPtr_08E4789C
    .4byte gDataPtr_08E478CC
    .global gDataPtr_08E4789C
gDataPtr_08E4789C:
    .4byte gDataPtr_08E456CC
    .4byte gDataPtr_08E478A8
    .4byte gDataPtr_08E478B4
    .global gDataPtr_08E478A8
gDataPtr_08E478A8:
    .4byte gDataPtr_08E456D0
    .4byte gDataPtr_08E478C0
    .4byte gNullScript
    .global gDataPtr_08E478B4
gDataPtr_08E478B4:
    .4byte gDataPtr_08E456D5
    .4byte gDataPtr_08E478C0
    .4byte gNullScript
    .global gDataPtr_08E478C0
gDataPtr_08E478C0:
    .4byte gDataPtr_08E456DA
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E478CC
gDataPtr_08E478CC:
    .4byte gDataPtr_08E45805
    .4byte gDataPtr_08E478D8
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E478D8
gDataPtr_08E478D8:
    .4byte gDataPtr_08E45809
    .4byte gDataPtr_08F0404C
    .4byte gNullScript
    .global gDataPtr_08E478E4
gDataPtr_08E478E4:
    .4byte gDataPtr_08E45816
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E478F0
gDataPtr_08E478F0:
    .4byte gDataPtr_08E4599F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E478FC
gDataPtr_08E478FC:
    .4byte gDataPtr_08E45B94
    .4byte gDataPtr_08E47920
    .4byte gDataPtr_08E47908
    .global gDataPtr_08E47908
gDataPtr_08E47908:
    .4byte gDataPtr_08E45B98
    .4byte gDataPtr_08E47914
    .4byte gDataPtr_08E47920
    .global gDataPtr_08E47914
gDataPtr_08E47914:
    .4byte gDataPtr_08E45B9C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E47920
gDataPtr_08E47920:
    .4byte gDataPtr_08E45DEA
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4792C
gDataPtr_08E4792C:
    .4byte gDataPtr_08E45F4F
    .4byte gDataPtr_08E47938
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E47938
gDataPtr_08E47938:
    .4byte gDataPtr_08E461CF
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E47944
gDataPtr_08E47944:
    .4byte gDataPtr_08E462F0
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E47950
gDataPtr_08E47950:
    .4byte gDataPtr_08E46400
    .4byte gDataPtr_08E4795C
    .4byte gDataPtr_08E47974
    .global gDataPtr_08E4795C
gDataPtr_08E4795C:
    .4byte gDataPtr_08E46404
    .4byte gDataPtr_08E47968
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E47968
gDataPtr_08E47968:
    .4byte gDataPtr_08E4654A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E47974
gDataPtr_08E47974:
    .4byte gDataPtr_08E4664F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E47980
gDataPtr_08E47980:
    .4byte gDataPtr_08E46751
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4798C
gDataPtr_08E4798C:
    .4byte gDataPtr_08E467C6
    .4byte gDataPtr_08E47998
    .4byte gDataPtr_08E479B0
    .global gDataPtr_08E47998
gDataPtr_08E47998:
    .4byte gDataPtr_08E467CA
    .4byte gDataPtr_08E479A4
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E479A4
gDataPtr_08E479A4:
    .4byte gDataPtr_08E46A0C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E479B0
gDataPtr_08E479B0:
    .4byte gDataPtr_08E46BBE
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E479BC
gDataPtr_08E479BC:
    .4byte gDataPtr_08E46E2D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E479C8
gDataPtr_08E479C8:
    .4byte gDataPtr_08E470F1
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E479D4
gDataPtr_08E479D4:
    .incbin "baserom.gba", 0xE479D4, 0x1EB
    .global gDataPtr_08E47BBF
gDataPtr_08E47BBF:
    .incbin "baserom.gba", 0xE47BBF, 0x4
    .global gDataPtr_08E47BC3
gDataPtr_08E47BC3:
    .incbin "baserom.gba", 0xE47BC3, 0x14C
    .global gDataPtr_08E47D0F
gDataPtr_08E47D0F:
    .incbin "baserom.gba", 0xE47D0F, 0x126
    .global gDataPtr_08E47E35
gDataPtr_08E47E35:
    .incbin "baserom.gba", 0xE47E35, 0xF5
    .global gDataPtr_08E47F2A
gDataPtr_08E47F2A:
    .incbin "baserom.gba", 0xE47F2A, 0x30D
    .global gDataPtr_08E48237
gDataPtr_08E48237:
    .incbin "baserom.gba", 0xE48237, 0x4
    .global gDataPtr_08E4823B
gDataPtr_08E4823B:
    .incbin "baserom.gba", 0xE4823B, 0xD0
    .global gDataPtr_08E4830B
gDataPtr_08E4830B:
    .incbin "baserom.gba", 0xE4830B, 0x94
    .global gDataPtr_08E4839F
gDataPtr_08E4839F:
    .incbin "baserom.gba", 0xE4839F, 0xCF
    .global gDataPtr_08E4846E
gDataPtr_08E4846E:
    .incbin "baserom.gba", 0xE4846E, 0x67D
    .global gDataPtr_08E48AEB
gDataPtr_08E48AEB:
    .incbin "baserom.gba", 0xE48AEB, 0x4
    .global gDataPtr_08E48AEF
gDataPtr_08E48AEF:
    .incbin "baserom.gba", 0xE48AEF, 0x85
    .global gDataPtr_08E48B74
gDataPtr_08E48B74:
    .incbin "baserom.gba", 0xE48B74, 0xC6
    .global gDataPtr_08E48C3A
gDataPtr_08E48C3A:
    .incbin "baserom.gba", 0xE48C3A, 0x11E
    .global gDataPtr_08E48D58
gDataPtr_08E48D58:
    .incbin "baserom.gba", 0xE48D58, 0x4
    .global gDataPtr_08E48D5C
gDataPtr_08E48D5C:
    .incbin "baserom.gba", 0xE48D5C, 0xB4
    .global gDataPtr_08E48E10
gDataPtr_08E48E10:
    .incbin "baserom.gba", 0xE48E10, 0xDE
    .global gDataPtr_08E48EEE
gDataPtr_08E48EEE:
    .incbin "baserom.gba", 0xE48EEE, 0x10F
    .global gDataPtr_08E48FFD
gDataPtr_08E48FFD:
    .incbin "baserom.gba", 0xE48FFD, 0xD9
    .global gDataPtr_08E490D6
gDataPtr_08E490D6:
    .incbin "baserom.gba", 0xE490D6, 0xC0
    .global gDataPtr_08E49196
gDataPtr_08E49196:
    .incbin "baserom.gba", 0xE49196, 0x4
    .global gDataPtr_08E4919A
gDataPtr_08E4919A:
    .incbin "baserom.gba", 0xE4919A, 0x5
    .global gDataPtr_08E4919F
gDataPtr_08E4919F:
    .incbin "baserom.gba", 0xE4919F, 0x5
    .global gDataPtr_08E491A4
gDataPtr_08E491A4:
    .incbin "baserom.gba", 0xE491A4, 0x13E
    .global gDataPtr_08E492E2
gDataPtr_08E492E2:
    .incbin "baserom.gba", 0xE492E2, 0x101
    .global gDataPtr_08E493E3
gDataPtr_08E493E3:
    .incbin "baserom.gba", 0xE493E3, 0xE1
    .global gDataPtr_08E494C4
gDataPtr_08E494C4:
    .incbin "baserom.gba", 0xE494C4, 0x4
    .global gDataPtr_08E494C8
gDataPtr_08E494C8:
    .incbin "baserom.gba", 0xE494C8, 0x5
    .global gDataPtr_08E494CD
gDataPtr_08E494CD:
    .incbin "baserom.gba", 0xE494CD, 0x5
    .global gDataPtr_08E494D2
gDataPtr_08E494D2:
    .incbin "baserom.gba", 0xE494D2, 0x14E
    .global gDataPtr_08E49620
gDataPtr_08E49620:
    .incbin "baserom.gba", 0xE49620, 0x4
    .global gDataPtr_08E49624
gDataPtr_08E49624:
    .incbin "baserom.gba", 0xE49624, 0xD
    .global gDataPtr_08E49631
gDataPtr_08E49631:
    .incbin "baserom.gba", 0xE49631, 0x1F9
    .global gDataPtr_08E4982A
gDataPtr_08E4982A:
    .incbin "baserom.gba", 0xE4982A, 0x1D2
    .global gDataPtr_08E499FC
gDataPtr_08E499FC:
    .incbin "baserom.gba", 0xE499FC, 0x4
    .global gDataPtr_08E49A00
gDataPtr_08E49A00:
    .incbin "baserom.gba", 0xE49A00, 0x4
    .global gDataPtr_08E49A04
gDataPtr_08E49A04:
    .incbin "baserom.gba", 0xE49A04, 0x1E0
    .global gDataPtr_08E49BE4
gDataPtr_08E49BE4:
    .incbin "baserom.gba", 0xE49BE4, 0x94
    .global gDataPtr_08E49C78
gDataPtr_08E49C78:
    .incbin "baserom.gba", 0xE49C78, 0x18C
    .global gDataPtr_08E49E04
gDataPtr_08E49E04:
    .incbin "baserom.gba", 0xE49E04, 0x217
    .global gDataPtr_08E4A01B
gDataPtr_08E4A01B:
    .incbin "baserom.gba", 0xE4A01B, 0x169
    .global gDataPtr_08E4A184
gDataPtr_08E4A184:
    .incbin "baserom.gba", 0xE4A184, 0x154
    .global gDataPtr_08E4A2D8
gDataPtr_08E4A2D8:
    .incbin "baserom.gba", 0xE4A2D8, 0x173
    .global gDataPtr_08E4A44B
gDataPtr_08E4A44B:
    .incbin "baserom.gba", 0xE4A44B, 0x4
    .global gDataPtr_08E4A44F
gDataPtr_08E4A44F:
    .incbin "baserom.gba", 0xE4A44F, 0x89
    .global gDataPtr_08E4A4D8
gDataPtr_08E4A4D8:
    .incbin "baserom.gba", 0xE4A4D8, 0xE5
    .global gDataPtr_08E4A5BD
gDataPtr_08E4A5BD:
    .incbin "baserom.gba", 0xE4A5BD, 0x94
    .global gDataPtr_08E4A651
gDataPtr_08E4A651:
    .incbin "baserom.gba", 0xE4A651, 0x253
    .global gDataPtr_08E4A8A4
gDataPtr_08E4A8A4:
    .4byte gDataPtr_08E479D4
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4A8B0
gDataPtr_08E4A8B0:
    .4byte gDataPtr_08E47BBF
    .4byte gDataPtr_08E4A8BC
    .4byte gDataPtr_08E4A8D4
    .global gDataPtr_08E4A8BC
gDataPtr_08E4A8BC:
    .4byte gDataPtr_08E47BC3
    .4byte gDataPtr_08E4A8C8
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E4A8C8
gDataPtr_08E4A8C8:
    .4byte gDataPtr_08E47D0F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4A8D4
gDataPtr_08E4A8D4:
    .4byte gDataPtr_08E47E35
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4A8E0
gDataPtr_08E4A8E0:
    .4byte gDataPtr_08E47F2A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4A8EC
gDataPtr_08E4A8EC:
    .4byte gDataPtr_08E48237
    .4byte gDataPtr_08E4A8F8
    .4byte gDataPtr_08E4A910
    .global gDataPtr_08E4A8F8
gDataPtr_08E4A8F8:
    .4byte gDataPtr_08E4823B
    .4byte gDataPtr_08E4A904
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E4A904
gDataPtr_08E4A904:
    .4byte gDataPtr_08E4830B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4A910
gDataPtr_08E4A910:
    .4byte gDataPtr_08E4839F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4A91C
gDataPtr_08E4A91C:
    .4byte gDataPtr_08E4846E
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4A928
gDataPtr_08E4A928:
    .4byte gDataPtr_08E48AEB
    .4byte gDataPtr_08E4A934
    .4byte gDataPtr_08E4A94C
    .global gDataPtr_08E4A934
gDataPtr_08E4A934:
    .4byte gDataPtr_08E48AEF
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4A940
gDataPtr_08E4A940:
    .4byte gDataPtr_08E48B74
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4A94C
gDataPtr_08E4A94C:
    .4byte gDataPtr_08E48C3A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4A958
gDataPtr_08E4A958:
    .4byte gDataPtr_08E48D58
    .4byte gDataPtr_08E4A964
    .4byte gDataPtr_08E4A97C
    .global gDataPtr_08E4A964
gDataPtr_08E4A964:
    .4byte gDataPtr_08E48D5C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4A970
gDataPtr_08E4A970:
    .4byte gDataPtr_08E48E10
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4A97C
gDataPtr_08E4A97C:
    .4byte gDataPtr_08E48EEE
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4A988
gDataPtr_08E4A988:
    .4byte gDataPtr_08E48FFD
    .4byte gDataPtr_08E4A9A0
    .4byte gDataPtr_08E4AA18
    .global gDataPtr_08E4A994
gDataPtr_08E4A994:
    .4byte gDataPtr_08E490D6
    .4byte gDataPtr_08E4A9A0
    .4byte gDataPtr_08E4AA18
    .global gDataPtr_08E4A9A0
gDataPtr_08E4A9A0:
    .4byte gDataPtr_08E49196
    .4byte gDataPtr_08E4A9AC
    .4byte gDataPtr_08E4A9B8
    .global gDataPtr_08E4A9AC
gDataPtr_08E4A9AC:
    .4byte gDataPtr_08E4919A
    .4byte gDataPtr_08E4A9C4
    .4byte gNullScript
    .global gDataPtr_08E4A9B8
gDataPtr_08E4A9B8:
    .4byte gDataPtr_08E4919F
    .4byte gDataPtr_08E4A9C4
    .4byte gNullScript
    .global gDataPtr_08E4A9C4
gDataPtr_08E4A9C4:
    .4byte gDataPtr_08E491A4
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4A9D0
gDataPtr_08E4A9D0:
    .4byte gDataPtr_08E492E2
    .4byte gDataPtr_08E4A9E8
    .4byte gDataPtr_08E4AA18
    .global gDataPtr_08E4A9DC
gDataPtr_08E4A9DC:
    .4byte gDataPtr_08E493E3
    .4byte gDataPtr_08E4A9E8
    .4byte gDataPtr_08E4AA18
    .global gDataPtr_08E4A9E8
gDataPtr_08E4A9E8:
    .4byte gDataPtr_08E494C4
    .4byte gDataPtr_08E4A9F4
    .4byte gDataPtr_08E4AA00
    .global gDataPtr_08E4A9F4
gDataPtr_08E4A9F4:
    .4byte gDataPtr_08E494C8
    .4byte gDataPtr_08E4AA0C
    .4byte gNullScript
    .global gDataPtr_08E4AA00
gDataPtr_08E4AA00:
    .4byte gDataPtr_08E494CD
    .4byte gDataPtr_08E4AA0C
    .4byte gNullScript
    .global gDataPtr_08E4AA0C
gDataPtr_08E4AA0C:
    .4byte gDataPtr_08E494D2
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4AA18
gDataPtr_08E4AA18:
    .4byte gDataPtr_08E49620
    .4byte gDataPtr_08E4AA24
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E4AA24
gDataPtr_08E4AA24:
    .4byte gDataPtr_08E49624
    .4byte gDataPtr_08F0404C
    .4byte gNullScript
    .global gDataPtr_08E4AA30
gDataPtr_08E4AA30:
    .4byte gDataPtr_08E49631
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4AA3C
gDataPtr_08E4AA3C:
    .4byte gDataPtr_08E4982A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4AA48
gDataPtr_08E4AA48:
    .4byte gDataPtr_08E499FC
    .4byte gDataPtr_08E4AA6C
    .4byte gDataPtr_08E4AA54
    .global gDataPtr_08E4AA54
gDataPtr_08E4AA54:
    .4byte gDataPtr_08E49A00
    .4byte gDataPtr_08E4AA60
    .4byte gDataPtr_08E4AA6C
    .global gDataPtr_08E4AA60
gDataPtr_08E4AA60:
    .4byte gDataPtr_08E49A04
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4AA6C
gDataPtr_08E4AA6C:
    .4byte gDataPtr_08E49BE4
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4AA78
gDataPtr_08E4AA78:
    .4byte gDataPtr_08E49C78
    .4byte gDataPtr_08E4AA84
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E4AA84
gDataPtr_08E4AA84:
    .4byte gDataPtr_08E49E04
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4AA90
gDataPtr_08E4AA90:
    .4byte gDataPtr_08E4A01B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4AA9C
gDataPtr_08E4AA9C:
    .4byte gDataPtr_08E4A184
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4AAA8
gDataPtr_08E4AAA8:
    .4byte gDataPtr_08E4A2D8
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4AAB4
gDataPtr_08E4AAB4:
    .4byte gDataPtr_08E4A44B
    .4byte gDataPtr_08E4AAC0
    .4byte gDataPtr_08E4AAD8
    .global gDataPtr_08E4AAC0
gDataPtr_08E4AAC0:
    .4byte gDataPtr_08E4A44F
    .4byte gDataPtr_08E4AACC
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E4AACC
gDataPtr_08E4AACC:
    .4byte gDataPtr_08E4A4D8
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4AAD8
gDataPtr_08E4AAD8:
    .4byte gDataPtr_08E4A5BD
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4AAE4
gDataPtr_08E4AAE4:
    .4byte gDataPtr_08E4A651
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4AAF0
gDataPtr_08E4AAF0:
    .incbin "baserom.gba", 0xE4AAF0, 0x1B5
    .global gDataPtr_08E4ACA5
gDataPtr_08E4ACA5:
    .incbin "baserom.gba", 0xE4ACA5, 0xAF
    .global gDataPtr_08E4AD54
gDataPtr_08E4AD54:
    .incbin "baserom.gba", 0xE4AD54, 0x256
    .global gDataPtr_08E4AFAA
gDataPtr_08E4AFAA:
    .incbin "baserom.gba", 0xE4AFAA, 0x4
    .global gDataPtr_08E4AFAE
gDataPtr_08E4AFAE:
    .incbin "baserom.gba", 0xE4AFAE, 0x212
    .global gDataPtr_08E4B1C0
gDataPtr_08E4B1C0:
    .incbin "baserom.gba", 0xE4B1C0, 0x188
    .global gDataPtr_08E4B348
gDataPtr_08E4B348:
    .incbin "baserom.gba", 0xE4B348, 0x1B2
    .global gDataPtr_08E4B4FA
gDataPtr_08E4B4FA:
    .incbin "baserom.gba", 0xE4B4FA, 0x4
    .global gDataPtr_08E4B4FE
gDataPtr_08E4B4FE:
    .incbin "baserom.gba", 0xE4B4FE, 0x1F0
    .global gDataPtr_08E4B6EE
gDataPtr_08E4B6EE:
    .incbin "baserom.gba", 0xE4B6EE, 0xD4
    .global gDataPtr_08E4B7C2
gDataPtr_08E4B7C2:
    .incbin "baserom.gba", 0xE4B7C2, 0x109
    .global gDataPtr_08E4B8CB
gDataPtr_08E4B8CB:
    .incbin "baserom.gba", 0xE4B8CB, 0x139
    .global gDataPtr_08E4BA04
gDataPtr_08E4BA04:
    .incbin "baserom.gba", 0xE4BA04, 0x4
    .global gDataPtr_08E4BA08
gDataPtr_08E4BA08:
    .incbin "baserom.gba", 0xE4BA08, 0x5
    .global gDataPtr_08E4BA0D
gDataPtr_08E4BA0D:
    .incbin "baserom.gba", 0xE4BA0D, 0x5
    .global gDataPtr_08E4BA12
gDataPtr_08E4BA12:
    .incbin "baserom.gba", 0xE4BA12, 0xD4
    .global gDataPtr_08E4BAE6
gDataPtr_08E4BAE6:
    .incbin "baserom.gba", 0xE4BAE6, 0x4
    .global gDataPtr_08E4BAEA
gDataPtr_08E4BAEA:
    .incbin "baserom.gba", 0xE4BAEA, 0xD
    .global gDataPtr_08E4BAF7
gDataPtr_08E4BAF7:
    .incbin "baserom.gba", 0xE4BAF7, 0x1C4
    .global gDataPtr_08E4BCBB
gDataPtr_08E4BCBB:
    .incbin "baserom.gba", 0xE4BCBB, 0x146
    .global gDataPtr_08E4BE01
gDataPtr_08E4BE01:
    .incbin "baserom.gba", 0xE4BE01, 0x4
    .global gDataPtr_08E4BE05
gDataPtr_08E4BE05:
    .incbin "baserom.gba", 0xE4BE05, 0x4
    .global gDataPtr_08E4BE09
gDataPtr_08E4BE09:
    .incbin "baserom.gba", 0xE4BE09, 0x165
    .global gDataPtr_08E4BF6E
gDataPtr_08E4BF6E:
    .incbin "baserom.gba", 0xE4BF6E, 0x1ED
    .global gDataPtr_08E4C15B
gDataPtr_08E4C15B:
    .incbin "baserom.gba", 0xE4C15B, 0xEC
    .global gDataPtr_08E4C247
gDataPtr_08E4C247:
    .incbin "baserom.gba", 0xE4C247, 0xF2
    .global gDataPtr_08E4C339
gDataPtr_08E4C339:
    .incbin "baserom.gba", 0xE4C339, 0x14C
    .global gDataPtr_08E4C485
gDataPtr_08E4C485:
    .incbin "baserom.gba", 0xE4C485, 0x203
    .global gDataPtr_08E4C688
gDataPtr_08E4C688:
    .incbin "baserom.gba", 0xE4C688, 0x120
    .global gDataPtr_08E4C7A8
gDataPtr_08E4C7A8:
    .incbin "baserom.gba", 0xE4C7A8, 0xAF
    .global gDataPtr_08E4C857
gDataPtr_08E4C857:
    .incbin "baserom.gba", 0xE4C857, 0xEF
    .global gDataPtr_08E4C946
gDataPtr_08E4C946:
    .incbin "baserom.gba", 0xE4C946, 0x112
    .global gDataPtr_08E4CA58
gDataPtr_08E4CA58:
    .incbin "baserom.gba", 0xE4CA58, 0x1AF
    .global gDataPtr_08E4CC07
gDataPtr_08E4CC07:
    .incbin "baserom.gba", 0xE4CC07, 0xAB
    .global gDataPtr_08E4CCB2
gDataPtr_08E4CCB2:
    .incbin "baserom.gba", 0xE4CCB2, 0x38A
    .global gDataPtr_08E4D03C
gDataPtr_08E4D03C:
    .4byte gDataPtr_08E4AAF0
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4D048
gDataPtr_08E4D048:
    .4byte gDataPtr_08E4ACA5
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4D054
gDataPtr_08E4D054:
    .4byte gDataPtr_08E4AD54
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4D060
gDataPtr_08E4D060:
    .4byte gDataPtr_08E4AFAA
    .4byte gDataPtr_08E4D06C
    .4byte gDataPtr_08E4D084
    .global gDataPtr_08E4D06C
gDataPtr_08E4D06C:
    .4byte gDataPtr_08E4AFAE
    .4byte gDataPtr_08E4D078
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E4D078
gDataPtr_08E4D078:
    .4byte gDataPtr_08E4B1C0
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4D084
gDataPtr_08E4D084:
    .4byte gDataPtr_08E4B348
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4D090
gDataPtr_08E4D090:
    .4byte gDataPtr_08E4B4FA
    .4byte gDataPtr_08E4D09C
    .4byte gDataPtr_08E4D0A8
    .global gDataPtr_08E4D09C
gDataPtr_08E4D09C:
    .4byte gDataPtr_08E4B4FE
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4D0A8
gDataPtr_08E4D0A8:
    .4byte gDataPtr_08E4B6EE
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4D0B4
gDataPtr_08E4D0B4:
    .4byte gDataPtr_08E4B7C2
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4D0C0
gDataPtr_08E4D0C0:
    .4byte gDataPtr_08E4B8CB
    .4byte gDataPtr_08E4D0CC
    .4byte gDataPtr_08E4D0FC
    .global gDataPtr_08E4D0CC
gDataPtr_08E4D0CC:
    .4byte gDataPtr_08E4BA04
    .4byte gDataPtr_08E4D0D8
    .4byte gDataPtr_08E4D0E4
    .global gDataPtr_08E4D0D8
gDataPtr_08E4D0D8:
    .4byte gDataPtr_08E4BA08
    .4byte gDataPtr_08E4D0F0
    .4byte gNullScript
    .global gDataPtr_08E4D0E4
gDataPtr_08E4D0E4:
    .4byte gDataPtr_08E4BA0D
    .4byte gDataPtr_08E4D0F0
    .4byte gNullScript
    .global gDataPtr_08E4D0F0
gDataPtr_08E4D0F0:
    .4byte gDataPtr_08E4BA12
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4D0FC
gDataPtr_08E4D0FC:
    .4byte gDataPtr_08E4BAE6
    .4byte gDataPtr_08E4D108
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E4D108
gDataPtr_08E4D108:
    .4byte gDataPtr_08E4BAEA
    .4byte gDataPtr_08F0404C
    .4byte gNullScript
    .global gDataPtr_08E4D114
gDataPtr_08E4D114:
    .4byte gDataPtr_08E4BAF7
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4D120
gDataPtr_08E4D120:
    .4byte gDataPtr_08E4BCBB
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4D12C
gDataPtr_08E4D12C:
    .4byte gDataPtr_08E4BE01
    .4byte gDataPtr_08E4D150
    .4byte gDataPtr_08E4D138
    .global gDataPtr_08E4D138
gDataPtr_08E4D138:
    .4byte gDataPtr_08E4BE05
    .4byte gDataPtr_08E4D144
    .4byte gDataPtr_08E4D150
    .global gDataPtr_08E4D144
gDataPtr_08E4D144:
    .4byte gDataPtr_08E4BE09
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4D150
gDataPtr_08E4D150:
    .4byte gDataPtr_08E4BF6E
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4D15C
gDataPtr_08E4D15C:
    .4byte gDataPtr_08E4C15B
    .4byte gDataPtr_08E4D168
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E4D168
gDataPtr_08E4D168:
    .4byte gDataPtr_08E4C247
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4D174
gDataPtr_08E4D174:
    .4byte gDataPtr_08E4C339
    .4byte gDataPtr_08E4D180
    .4byte gDataPtr_08E4D18C
    .global gDataPtr_08E4D180
gDataPtr_08E4D180:
    .4byte gDataPtr_08E4C485
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4D18C
gDataPtr_08E4D18C:
    .4byte gDataPtr_08E4C688
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4D198
gDataPtr_08E4D198:
    .4byte gDataPtr_08E4C7A8
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4D1A4
gDataPtr_08E4D1A4:
    .4byte gDataPtr_08E4C857
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4D1B0
gDataPtr_08E4D1B0:
    .4byte gDataPtr_08E4C946
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4D1BC
gDataPtr_08E4D1BC:
    .4byte gDataPtr_08E4CA58
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4D1C8
gDataPtr_08E4D1C8:
    .4byte gDataPtr_08E4CC07
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4D1D4
gDataPtr_08E4D1D4:
    .4byte gDataPtr_08E4CCB2
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E4D1E0
gDataPtr_08E4D1E0:
    .incbin "baserom.gba", 0xE4D1E0, 0x205
    .global gDataPtr_08E4D3E5
gDataPtr_08E4D3E5:
    .incbin "baserom.gba", 0xE4D3E5, 0x4
    .global gDataPtr_08E4D3E9
gDataPtr_08E4D3E9:
    .incbin "baserom.gba", 0xE4D3E9, 0x21E
    .global gDataPtr_08E4D607
gDataPtr_08E4D607:
    .incbin "baserom.gba", 0xE4D607, 0x10D
    .global gDataPtr_08E4D714
gDataPtr_08E4D714:
    .incbin "baserom.gba", 0xE4D714, 0x28D
    .global gDataPtr_08E4D9A1
gDataPtr_08E4D9A1:
    .incbin "baserom.gba", 0xE4D9A1, 0x247
    .global gDataPtr_08E4DBE8
gDataPtr_08E4DBE8:
    .incbin "baserom.gba", 0xE4DBE8, 0x4
    .global gDataPtr_08E4DBEC
gDataPtr_08E4DBEC:
    .incbin "baserom.gba", 0xE4DBEC, 0x154
    .global gDataPtr_08E4DD40
gDataPtr_08E4DD40:
    .incbin "baserom.gba", 0xE4DD40, 0x79
    .global gDataPtr_08E4DDB9
gDataPtr_08E4DDB9:
    .incbin "baserom.gba", 0xE4DDB9, 0xFB
    .global gDataPtr_08E4DEB4
gDataPtr_08E4DEB4:
    .incbin "baserom.gba", 0xE4DEB4, 0x243
    .global gDataPtr_08E4E0F7
gDataPtr_08E4E0F7:
    .incbin "baserom.gba", 0xE4E0F7, 0x125
    .global gDataPtr_08E4E21C
gDataPtr_08E4E21C:
    .incbin "baserom.gba", 0xE4E21C, 0x1DB
    .global gDataPtr_08E4E3F7
gDataPtr_08E4E3F7:
    .incbin "baserom.gba", 0xE4E3F7, 0x4
    .global gDataPtr_08E4E3FB
gDataPtr_08E4E3FB:
    .incbin "baserom.gba", 0xE4E3FB, 0x5
    .global gDataPtr_08E4E400
gDataPtr_08E4E400:
    .incbin "baserom.gba", 0xE4E400, 0x5
    .global gDataPtr_08E4E405
gDataPtr_08E4E405:
    .incbin "baserom.gba", 0xE4E405, 0xCD
    .global gDataPtr_08E4E4D2
gDataPtr_08E4E4D2:
    .incbin "baserom.gba", 0xE4E4D2, 0x4
    .global gDataPtr_08E4E4D6
gDataPtr_08E4E4D6:
    .incbin "baserom.gba", 0xE4E4D6, 0xD
    .global gDataPtr_08E4E4E3
gDataPtr_08E4E4E3:
    .incbin "baserom.gba", 0xE4E4E3, 0x51D
    .global gDataPtr_08E4EA00
gDataPtr_08E4EA00:
    .incbin "baserom.gba", 0xE4EA00, 0x3C6
    .global gDataPtr_08E4EDC6
gDataPtr_08E4EDC6:
    .incbin "baserom.gba", 0xE4EDC6, 0x4D
    .global gDataPtr_08E4EE13
gDataPtr_08E4EE13:
    .incbin "baserom.gba", 0xE4EE13, 0x325
    .global gDataPtr_08E4F138
gDataPtr_08E4F138:
    .incbin "baserom.gba", 0xE4F138, 0x4
    .global gDataPtr_08E4F13C
gDataPtr_08E4F13C:
    .incbin "baserom.gba", 0xE4F13C, 0x4
    .global gDataPtr_08E4F140
gDataPtr_08E4F140:
    .incbin "baserom.gba", 0xE4F140, 0x222
    .global gDataPtr_08E4F362
gDataPtr_08E4F362:
    .incbin "baserom.gba", 0xE4F362, 0x1ED
    .global gDataPtr_08E4F54F
gDataPtr_08E4F54F:
    .incbin "baserom.gba", 0xE4F54F, 0x184
    .global gDataPtr_08E4F6D3
gDataPtr_08E4F6D3:
    .incbin "baserom.gba", 0xE4F6D3, 0xEA
    .global gDataPtr_08E4F7BD
gDataPtr_08E4F7BD:
    .incbin "baserom.gba", 0xE4F7BD, 0x2DF
    .global gDataPtr_08E4FA9C
gDataPtr_08E4FA9C:
    .incbin "baserom.gba", 0xE4FA9C, 0x4
    .global gDataPtr_08E4FAA0
gDataPtr_08E4FAA0:
    .incbin "baserom.gba", 0xE4FAA0, 0x1E9
    .global gDataPtr_08E4FC89
gDataPtr_08E4FC89:
    .incbin "baserom.gba", 0xE4FC89, 0xC8
    .global gDataPtr_08E4FD51
gDataPtr_08E4FD51:
    .incbin "baserom.gba", 0xE4FD51, 0xF2
    .global gDataPtr_08E4FE43
gDataPtr_08E4FE43:
    .incbin "baserom.gba", 0xE4FE43, 0x1BD
    .global gDataPtr_08E50000
gDataPtr_08E50000:
    .incbin "baserom.gba", 0xE50000, 0x4
    .global gDataPtr_08E50004
gDataPtr_08E50004:
    .incbin "baserom.gba", 0xE50004, 0xB8
    .global gDataPtr_08E500BC
gDataPtr_08E500BC:
    .incbin "baserom.gba", 0xE500BC, 0x101
    .global gDataPtr_08E501BD
gDataPtr_08E501BD:
    .incbin "baserom.gba", 0xE501BD, 0x171
    .global gDataPtr_08E5032E
gDataPtr_08E5032E:
    .incbin "baserom.gba", 0xE5032E, 0x144
    .global gDataPtr_08E50472
gDataPtr_08E50472:
    .incbin "baserom.gba", 0xE50472, 0x2EA
    .global gDataPtr_08E5075C
gDataPtr_08E5075C:
    .incbin "baserom.gba", 0xE5075C, 0x74C
    .global gDataPtr_08E50EA8
gDataPtr_08E50EA8:
    .4byte gDataPtr_08E4D1E0
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E50EB4
gDataPtr_08E50EB4:
    .4byte gDataPtr_08E4D3E5
    .4byte gDataPtr_08E50EC0
    .4byte gDataPtr_08E50ED8
    .global gDataPtr_08E50EC0
gDataPtr_08E50EC0:
    .4byte gDataPtr_08E4D3E9
    .4byte gDataPtr_08E50ECC
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E50ECC
gDataPtr_08E50ECC:
    .4byte gDataPtr_08E4D607
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E50ED8
gDataPtr_08E50ED8:
    .4byte gDataPtr_08E4D714
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E50EE4
gDataPtr_08E50EE4:
    .4byte gDataPtr_08E4D9A1
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E50EF0
gDataPtr_08E50EF0:
    .4byte gDataPtr_08E4DBE8
    .4byte gDataPtr_08E50EFC
    .4byte gDataPtr_08E50F14
    .global gDataPtr_08E50EFC
gDataPtr_08E50EFC:
    .4byte gDataPtr_08E4DBEC
    .4byte gDataPtr_08E50F08
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E50F08
gDataPtr_08E50F08:
    .4byte gDataPtr_08E4DD40
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E50F14
gDataPtr_08E50F14:
    .4byte gDataPtr_08E4DDB9
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E50F20
gDataPtr_08E50F20:
    .4byte gDataPtr_08E4DEB4
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E50F2C
gDataPtr_08E50F2C:
    .4byte gDataPtr_08E4E0F7
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E50F38
gDataPtr_08E50F38:
    .4byte gDataPtr_08E4E21C
    .4byte gDataPtr_08E50F44
    .4byte gDataPtr_08E50F74
    .global gDataPtr_08E50F44
gDataPtr_08E50F44:
    .4byte gDataPtr_08E4E3F7
    .4byte gDataPtr_08E50F50
    .4byte gDataPtr_08E50F5C
    .global gDataPtr_08E50F50
gDataPtr_08E50F50:
    .4byte gDataPtr_08E4E3FB
    .4byte gDataPtr_08E50F68
    .4byte gNullScript
    .global gDataPtr_08E50F5C
gDataPtr_08E50F5C:
    .4byte gDataPtr_08E4E400
    .4byte gDataPtr_08E50F68
    .4byte gNullScript
    .global gDataPtr_08E50F68
gDataPtr_08E50F68:
    .4byte gDataPtr_08E4E405
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E50F74
gDataPtr_08E50F74:
    .4byte gDataPtr_08E4E4D2
    .4byte gDataPtr_08E50F80
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E50F80
gDataPtr_08E50F80:
    .4byte gDataPtr_08E4E4D6
    .4byte gDataPtr_08F0404C
    .4byte gNullScript
    .global gDataPtr_08E50F8C
gDataPtr_08E50F8C:
    .4byte gDataPtr_08E4E4E3
    .4byte gDataPtr_08E50F98
    .4byte gDataPtr_08E50FA4
    .global gDataPtr_08E50F98
gDataPtr_08E50F98:
    .4byte gDataPtr_08E4EA00
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E50FA4
gDataPtr_08E50FA4:
    .4byte gDataPtr_08E4EDC6
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E50FB0
gDataPtr_08E50FB0:
    .4byte gDataPtr_08E4EE13
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E50FBC
gDataPtr_08E50FBC:
    .4byte gDataPtr_08E4F138
    .4byte gDataPtr_08E50FE0
    .4byte gDataPtr_08E50FC8
    .global gDataPtr_08E50FC8
gDataPtr_08E50FC8:
    .4byte gDataPtr_08E4F13C
    .4byte gDataPtr_08E50FD4
    .4byte gDataPtr_08E50FE0
    .global gDataPtr_08E50FD4
gDataPtr_08E50FD4:
    .4byte gDataPtr_08E4F140
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E50FE0
gDataPtr_08E50FE0:
    .4byte gDataPtr_08E4F362
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E50FEC
gDataPtr_08E50FEC:
    .4byte gDataPtr_08E4F54F
    .4byte gDataPtr_08E50FF8
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E50FF8
gDataPtr_08E50FF8:
    .4byte gDataPtr_08E4F6D3
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E51004
gDataPtr_08E51004:
    .4byte gDataPtr_08E4F7BD
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E51010
gDataPtr_08E51010:
    .4byte gDataPtr_08E4FA9C
    .4byte gDataPtr_08E5101C
    .4byte gDataPtr_08E51034
    .global gDataPtr_08E5101C
gDataPtr_08E5101C:
    .4byte gDataPtr_08E4FAA0
    .4byte gDataPtr_08E51028
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E51028
gDataPtr_08E51028:
    .4byte gDataPtr_08E4FC89
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E51034
gDataPtr_08E51034:
    .4byte gDataPtr_08E4FD51
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E51040
gDataPtr_08E51040:
    .4byte gDataPtr_08E4FE43
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5104C
gDataPtr_08E5104C:
    .4byte gDataPtr_08E50000
    .4byte gDataPtr_08E51058
    .4byte gDataPtr_08E51070
    .global gDataPtr_08E51058
gDataPtr_08E51058:
    .4byte gDataPtr_08E50004
    .4byte gDataPtr_08E51064
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E51064
gDataPtr_08E51064:
    .4byte gDataPtr_08E500BC
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E51070
gDataPtr_08E51070:
    .4byte gDataPtr_08E501BD
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5107C
gDataPtr_08E5107C:
    .4byte gDataPtr_08E5032E
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E51088
gDataPtr_08E51088:
    .4byte gDataPtr_08E50472
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E51094
gDataPtr_08E51094:
    .4byte gDataPtr_08E5075C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E510A0
gDataPtr_08E510A0:
    .incbin "baserom.gba", 0xE510A0, 0xFD
    .global gDataPtr_08E5119D
gDataPtr_08E5119D:
    .incbin "baserom.gba", 0xE5119D, 0x142
    .global gDataPtr_08E512DF
gDataPtr_08E512DF:
    .incbin "baserom.gba", 0xE512DF, 0x1AD
    .global gDataPtr_08E5148C
gDataPtr_08E5148C:
    .incbin "baserom.gba", 0xE5148C, 0x116
    .global gDataPtr_08E515A2
gDataPtr_08E515A2:
    .incbin "baserom.gba", 0xE515A2, 0x201
    .global gDataPtr_08E517A3
gDataPtr_08E517A3:
    .incbin "baserom.gba", 0xE517A3, 0x104
    .global gDataPtr_08E518A7
gDataPtr_08E518A7:
    .incbin "baserom.gba", 0xE518A7, 0x1D
    .global gDataPtr_08E518C4
gDataPtr_08E518C4:
    .incbin "baserom.gba", 0xE518C4, 0x847
    .global gDataPtr_08E5210B
gDataPtr_08E5210B:
    .incbin "baserom.gba", 0xE5210B, 0x21A
    .global gDataPtr_08E52325
gDataPtr_08E52325:
    .incbin "baserom.gba", 0xE52325, 0x44C
    .global gDataPtr_08E52771
gDataPtr_08E52771:
    .incbin "baserom.gba", 0xE52771, 0x458
    .global gDataPtr_08E52BC9
gDataPtr_08E52BC9:
    .incbin "baserom.gba", 0xE52BC9, 0x509
    .global gDataPtr_08E530D2
gDataPtr_08E530D2:
    .incbin "baserom.gba", 0xE530D2, 0xD0
    .global gDataPtr_08E531A2
gDataPtr_08E531A2:
    .incbin "baserom.gba", 0xE531A2, 0xE7
    .global gDataPtr_08E53289
gDataPtr_08E53289:
    .incbin "baserom.gba", 0xE53289, 0x2E0
    .global gDataPtr_08E53569
gDataPtr_08E53569:
    .incbin "baserom.gba", 0xE53569, 0xA
    .global gDataPtr_08E53573
gDataPtr_08E53573:
    .incbin "baserom.gba", 0xE53573, 0xFE1
    .global gDataPtr_08E54554
gDataPtr_08E54554:
    .incbin "baserom.gba", 0xE54554, 0x13B
    .global gDataPtr_08E5468F
gDataPtr_08E5468F:
    .incbin "baserom.gba", 0xE5468F, 0x13A
    .global gDataPtr_08E547C9
gDataPtr_08E547C9:
    .incbin "baserom.gba", 0xE547C9, 0x142
    .global gDataPtr_08E5490B
gDataPtr_08E5490B:
    .incbin "baserom.gba", 0xE5490B, 0x133
    .global gDataPtr_08E54A3E
gDataPtr_08E54A3E:
    .incbin "baserom.gba", 0xE54A3E, 0x23D
    .global gDataPtr_08E54C7B
gDataPtr_08E54C7B:
    .incbin "baserom.gba", 0xE54C7B, 0x9D6
    .global gDataPtr_08E55651
gDataPtr_08E55651:
    .incbin "baserom.gba", 0xE55651, 0x1D0
    .global gDataPtr_08E55821
gDataPtr_08E55821:
    .incbin "baserom.gba", 0xE55821, 0xD2
    .global gDataPtr_08E558F3
gDataPtr_08E558F3:
    .incbin "baserom.gba", 0xE558F3, 0xF6
    .global gDataPtr_08E559E9
gDataPtr_08E559E9:
    .incbin "baserom.gba", 0xE559E9, 0xF1
    .global gDataPtr_08E55ADA
gDataPtr_08E55ADA:
    .incbin "baserom.gba", 0xE55ADA, 0xFD
    .global gDataPtr_08E55BD7
gDataPtr_08E55BD7:
    .incbin "baserom.gba", 0xE55BD7, 0x4BD
    .global gDataPtr_08E56094
gDataPtr_08E56094:
    .incbin "baserom.gba", 0xE56094, 0x16C
    .global gDataPtr_08E56200
gDataPtr_08E56200:
    .incbin "baserom.gba", 0xE56200, 0x10B
    .global gDataPtr_08E5630B
gDataPtr_08E5630B:
    .incbin "baserom.gba", 0xE5630B, 0x10A
    .global gDataPtr_08E56415
gDataPtr_08E56415:
    .incbin "baserom.gba", 0xE56415, 0x113
    .global gDataPtr_08E56528
gDataPtr_08E56528:
    .incbin "baserom.gba", 0xE56528, 0x12C
    .global gDataPtr_08E56654
gDataPtr_08E56654:
    .incbin "baserom.gba", 0xE56654, 0x19C
    .global gDataPtr_08E567F0
gDataPtr_08E567F0:
    .incbin "baserom.gba", 0xE567F0, 0xD4
    .global gDataPtr_08E568C4
gDataPtr_08E568C4:
    .incbin "baserom.gba", 0xE568C4, 0x892
    .global gDataPtr_08E57156
gDataPtr_08E57156:
    .incbin "baserom.gba", 0xE57156, 0x1298
    .global gDataPtr_08E583EE
gDataPtr_08E583EE:
    .incbin "baserom.gba", 0xE583EE, 0x714
    .global gDataPtr_08E58B02
gDataPtr_08E58B02:
    .incbin "baserom.gba", 0xE58B02, 0xC0
    .global gDataPtr_08E58BC2
gDataPtr_08E58BC2:
    .incbin "baserom.gba", 0xE58BC2, 0x2B8
    .global gDataPtr_08E58E7A
gDataPtr_08E58E7A:
    .incbin "baserom.gba", 0xE58E7A, 0x1E7D
    .global gDataPtr_08E5ACF7
gDataPtr_08E5ACF7:
    .incbin "baserom.gba", 0xE5ACF7, 0xBC
    .global gDataPtr_08E5ADB3
gDataPtr_08E5ADB3:
    .incbin "baserom.gba", 0xE5ADB3, 0x1F3
    .global gDataPtr_08E5AFA6
gDataPtr_08E5AFA6:
    .incbin "baserom.gba", 0xE5AFA6, 0x2CE
    .global gDataPtr_08E5B274
gDataPtr_08E5B274:
    .incbin "baserom.gba", 0xE5B274, 0x48
    .global gDataPtr_08E5B2BC
gDataPtr_08E5B2BC:
    .incbin "baserom.gba", 0xE5B2BC, 0x7D4
    .global gDataPtr_08E5BA90
gDataPtr_08E5BA90:
    .incbin "baserom.gba", 0xE5BA90, 0xE97
    .global gDataPtr_08E5C927
gDataPtr_08E5C927:
    .incbin "baserom.gba", 0xE5C927, 0xA3
    .global gDataPtr_08E5C9CA
gDataPtr_08E5C9CA:
    .incbin "baserom.gba", 0xE5C9CA, 0x1E8
    .global gDataPtr_08E5CBB2
gDataPtr_08E5CBB2:
    .incbin "baserom.gba", 0xE5CBB2, 0x6
    .global gDataPtr_08E5CBB8
gDataPtr_08E5CBB8:
    .4byte gDataPtr_08E510A0
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CBC4
gDataPtr_08E5CBC4:
    .4byte gDataPtr_08E5119D
    .4byte gDataPtr_08E5CBD0
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E5CBD0
gDataPtr_08E5CBD0:
    .4byte gDataPtr_08E512DF
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CBDC
gDataPtr_08E5CBDC:
    .4byte gDataPtr_08E5148C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CBE8
gDataPtr_08E5CBE8:
    .4byte gDataPtr_08E515A2
    .4byte gDataPtr_08E5CBF4
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E5CBF4
gDataPtr_08E5CBF4:
    .4byte gDataPtr_08E517A3
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CC00
gDataPtr_08E5CC00:
    .4byte gDataPtr_08E518A7
    .4byte gDataPtr_08E5CC0C
    .4byte gNullScript
    .global gDataPtr_08E5CC0C
gDataPtr_08E5CC0C:
    .4byte gDataPtr_08E518C4
    .4byte gDataPtr_08E5CC18
    .4byte gNullScript
    .global gDataPtr_08E5CC18
gDataPtr_08E5CC18:
    .4byte gDataPtr_08E5210B
    .4byte gDataPtr_08E5CC24
    .4byte gNullScript
    .global gDataPtr_08E5CC24
gDataPtr_08E5CC24:
    .4byte gDataPtr_08E52325
    .4byte gDataPtr_08E5CC30
    .4byte gNullScript
    .global gDataPtr_08E5CC30
gDataPtr_08E5CC30:
    .4byte gDataPtr_08E52771
    .4byte gDataPtr_08E5CC3C
    .4byte gNullScript
    .global gDataPtr_08E5CC3C
gDataPtr_08E5CC3C:
    .4byte gDataPtr_08E52BC9
    .4byte gDataPtr_08E5CC48
    .4byte gNullScript
    .global gDataPtr_08E5CC48
gDataPtr_08E5CC48:
    .4byte gDataPtr_08E530D2
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CC54
gDataPtr_08E5CC54:
    .4byte gDataPtr_08E531A2
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CC60
gDataPtr_08E5CC60:
    .4byte gDataPtr_08E53289
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CC6C
gDataPtr_08E5CC6C:
    .4byte gDataPtr_08E53569
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CC78
gDataPtr_08E5CC78:
    .4byte gDataPtr_08E53573
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CC84
gDataPtr_08E5CC84:
    .4byte gDataPtr_08E54554
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CC90
gDataPtr_08E5CC90:
    .4byte gDataPtr_08E5468F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CC9C
gDataPtr_08E5CC9C:
    .4byte gDataPtr_08E547C9
    .4byte gDataPtr_08E5CCA8
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E5CCA8
gDataPtr_08E5CCA8:
    .4byte gDataPtr_08E5490B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CCB4
gDataPtr_08E5CCB4:
    .4byte gDataPtr_08E54A3E
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CCC0
gDataPtr_08E5CCC0:
    .4byte gDataPtr_08E54C7B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CCCC
gDataPtr_08E5CCCC:
    .4byte gDataPtr_08E55651
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CCD8
gDataPtr_08E5CCD8:
    .4byte gDataPtr_08E55821
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CCE4
gDataPtr_08E5CCE4:
    .4byte gDataPtr_08E558F3
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CCF0
gDataPtr_08E5CCF0:
    .4byte gDataPtr_08E559E9
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CCFC
gDataPtr_08E5CCFC:
    .4byte gDataPtr_08E55ADA
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CD08
gDataPtr_08E5CD08:
    .4byte gDataPtr_08E55BD7
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CD14
gDataPtr_08E5CD14:
    .4byte gDataPtr_08E56094
    .4byte gDataPtr_08E5CD20
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E5CD20
gDataPtr_08E5CD20:
    .4byte gDataPtr_08E56200
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CD2C
gDataPtr_08E5CD2C:
    .4byte gDataPtr_08E5630B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CD38
gDataPtr_08E5CD38:
    .4byte gDataPtr_08E56415
    .4byte gDataPtr_08E5CD44
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E5CD44
gDataPtr_08E5CD44:
    .4byte gDataPtr_08E56528
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CD50
gDataPtr_08E5CD50:
    .4byte gDataPtr_08E56654
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CD5C
gDataPtr_08E5CD5C:
    .4byte gDataPtr_08E567F0
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CD68
gDataPtr_08E5CD68:
    .4byte gDataPtr_08E568C4
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CD74
gDataPtr_08E5CD74:
    .4byte gDataPtr_08E57156
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CD80
gDataPtr_08E5CD80:
    .4byte gDataPtr_08E583EE
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CD8C
gDataPtr_08E5CD8C:
    .4byte gDataPtr_08E58B02
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CD98
gDataPtr_08E5CD98:
    .4byte gDataPtr_08E58BC2
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CDA4
gDataPtr_08E5CDA4:
    .4byte gDataPtr_08E58E7A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CDB0
gDataPtr_08E5CDB0:
    .4byte gDataPtr_08E5ACF7
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CDBC
gDataPtr_08E5CDBC:
    .4byte gDataPtr_08E5ADB3
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CDC8
gDataPtr_08E5CDC8:
    .4byte gDataPtr_08E5AFA6
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CDD4
gDataPtr_08E5CDD4:
    .4byte gDataPtr_08E5B274
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CDE0
gDataPtr_08E5CDE0:
    .4byte gDataPtr_08E5B2BC
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CDEC
gDataPtr_08E5CDEC:
    .4byte gDataPtr_08E5BA90
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CDF8
gDataPtr_08E5CDF8:
    .4byte gDataPtr_08E5C927
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CE04
gDataPtr_08E5CE04:
    .4byte gDataPtr_08E5C9CA
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CE10
gDataPtr_08E5CE10:
    .4byte gDataPtr_08E5CBB2
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5CE1C
gDataPtr_08E5CE1C:
    .incbin "baserom.gba", 0xE5CE1C, 0x6D
    .global gDataPtr_08E5CE89
gDataPtr_08E5CE89:
    .incbin "baserom.gba", 0xE5CE89, 0x166
    .global gDataPtr_08E5CFEF
gDataPtr_08E5CFEF:
    .incbin "baserom.gba", 0xE5CFEF, 0x1BB
    .global gDataPtr_08E5D1AA
gDataPtr_08E5D1AA:
    .incbin "baserom.gba", 0xE5D1AA, 0x146
    .global gDataPtr_08E5D2F0
gDataPtr_08E5D2F0:
    .incbin "baserom.gba", 0xE5D2F0, 0x10E
    .global gDataPtr_08E5D3FE
gDataPtr_08E5D3FE:
    .incbin "baserom.gba", 0xE5D3FE, 0xE3
    .global gDataPtr_08E5D4E1
gDataPtr_08E5D4E1:
    .incbin "baserom.gba", 0xE5D4E1, 0x186
    .global gDataPtr_08E5D667
gDataPtr_08E5D667:
    .incbin "baserom.gba", 0xE5D667, 0xCF
    .global gDataPtr_08E5D736
gDataPtr_08E5D736:
    .incbin "baserom.gba", 0xE5D736, 0xFB
    .global gDataPtr_08E5D831
gDataPtr_08E5D831:
    .incbin "baserom.gba", 0xE5D831, 0x4
    .global gDataPtr_08E5D835
gDataPtr_08E5D835:
    .incbin "baserom.gba", 0xE5D835, 0x2EB
    .global gDataPtr_08E5DB20
gDataPtr_08E5DB20:
    .incbin "baserom.gba", 0xE5DB20, 0x2DB
    .global gDataPtr_08E5DDFB
gDataPtr_08E5DDFB:
    .incbin "baserom.gba", 0xE5DDFB, 0x4
    .global gDataPtr_08E5DDFF
gDataPtr_08E5DDFF:
    .incbin "baserom.gba", 0xE5DDFF, 0x156
    .global gDataPtr_08E5DF55
gDataPtr_08E5DF55:
    .incbin "baserom.gba", 0xE5DF55, 0x1CF
    .global gDataPtr_08E5E124
gDataPtr_08E5E124:
    .incbin "baserom.gba", 0xE5E124, 0x194
    .global gDataPtr_08E5E2B8
gDataPtr_08E5E2B8:
    .incbin "baserom.gba", 0xE5E2B8, 0x5D4
    .global gDataPtr_08E5E88C
gDataPtr_08E5E88C:
    .incbin "baserom.gba", 0xE5E88C, 0x40E
    .global gDataPtr_08E5EC9A
gDataPtr_08E5EC9A:
    .incbin "baserom.gba", 0xE5EC9A, 0x227
    .global gDataPtr_08E5EEC1
gDataPtr_08E5EEC1:
    .incbin "baserom.gba", 0xE5EEC1, 0xE7
    .global gDataPtr_08E5EFA8
gDataPtr_08E5EFA8:
    .incbin "baserom.gba", 0xE5EFA8, 0x20A
    .global gDataPtr_08E5F1B2
gDataPtr_08E5F1B2:
    .incbin "baserom.gba", 0xE5F1B2, 0x4
    .global gDataPtr_08E5F1B6
gDataPtr_08E5F1B6:
    .incbin "baserom.gba", 0xE5F1B6, 0x4
    .global gDataPtr_08E5F1BA
gDataPtr_08E5F1BA:
    .incbin "baserom.gba", 0xE5F1BA, 0x9D
    .global gDataPtr_08E5F257
gDataPtr_08E5F257:
    .incbin "baserom.gba", 0xE5F257, 0x2F2
    .global gDataPtr_08E5F549
gDataPtr_08E5F549:
    .incbin "baserom.gba", 0xE5F549, 0x4
    .global gDataPtr_08E5F54D
gDataPtr_08E5F54D:
    .incbin "baserom.gba", 0xE5F54D, 0xDD
    .global gDataPtr_08E5F62A
gDataPtr_08E5F62A:
    .incbin "baserom.gba", 0xE5F62A, 0xF6
    .global gDataPtr_08E5F720
gDataPtr_08E5F720:
    .incbin "baserom.gba", 0xE5F720, 0x4
    .global gDataPtr_08E5F724
gDataPtr_08E5F724:
    .incbin "baserom.gba", 0xE5F724, 0x3C
    .global gDataPtr_08E5F760
gDataPtr_08E5F760:
    .incbin "baserom.gba", 0xE5F760, 0x6E
    .global gDataPtr_08E5F7CE
gDataPtr_08E5F7CE:
    .incbin "baserom.gba", 0xE5F7CE, 0x47
    .global gDataPtr_08E5F815
gDataPtr_08E5F815:
    .incbin "baserom.gba", 0xE5F815, 0x4
    .global gDataPtr_08E5F819
gDataPtr_08E5F819:
    .incbin "baserom.gba", 0xE5F819, 0xF
    .global gDataPtr_08E5F828
gDataPtr_08E5F828:
    .4byte gDataPtr_08E5CE1C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5F834
gDataPtr_08E5F834:
    .4byte gDataPtr_08E5CE89
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5F840
gDataPtr_08E5F840:
    .4byte gDataPtr_08E5CFEF
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5F84C
gDataPtr_08E5F84C:
    .4byte gDataPtr_08E5D1AA
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5F858
gDataPtr_08E5F858:
    .4byte gDataPtr_08E5D2F0
    .4byte gDataPtr_08E5F864
    .4byte gDataPtr_08E5F9A8
    .global gDataPtr_08E5F864
gDataPtr_08E5F864:
    .4byte gDataPtr_08E5D3FE
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5F870
gDataPtr_08E5F870:
    .4byte gDataPtr_08E5D4E1
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5F87C
gDataPtr_08E5F87C:
    .4byte gDataPtr_08E5D667
    .4byte gDataPtr_08E5F888
    .4byte gDataPtr_08E5F9A8
    .global gDataPtr_08E5F888
gDataPtr_08E5F888:
    .4byte gDataPtr_08E5D736
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5F894
gDataPtr_08E5F894:
    .4byte gDataPtr_08E5D831
    .4byte gDataPtr_08E5F8A0
    .4byte gDataPtr_08E5F8AC
    .global gDataPtr_08E5F8A0
gDataPtr_08E5F8A0:
    .4byte gDataPtr_08E5D835
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5F8AC
gDataPtr_08E5F8AC:
    .4byte gDataPtr_08E5DB20
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5F8B8
gDataPtr_08E5F8B8:
    .4byte gDataPtr_08E5DDFB
    .4byte gDataPtr_08E5F8C4
    .4byte gDataPtr_08E5F8D0
    .global gDataPtr_08E5F8C4
gDataPtr_08E5F8C4:
    .4byte gDataPtr_08E5DDFF
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5F8D0
gDataPtr_08E5F8D0:
    .4byte gDataPtr_08E5DF55
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5F8DC
gDataPtr_08E5F8DC:
    .4byte gDataPtr_08E5E124
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5F8E8
gDataPtr_08E5F8E8:
    .4byte gDataPtr_08E5E2B8
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5F8F4
gDataPtr_08E5F8F4:
    .4byte gDataPtr_08E5E88C
    .4byte gDataPtr_08E5F900
    .4byte gNullScript
    .global gDataPtr_08E5F900
gDataPtr_08E5F900:
    .4byte gDataPtr_08E5EC9A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5F90C
gDataPtr_08E5F90C:
    .4byte gDataPtr_08E5EEC1
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5F918
gDataPtr_08E5F918:
    .4byte gDataPtr_08E5EFA8
    .4byte gDataPtr_08E5F924
    .4byte gDataPtr_08E5F930
    .global gDataPtr_08E5F924
gDataPtr_08E5F924:
    .4byte gDataPtr_08E5F1B2
    .4byte gDataPtr_08E5F93C
    .4byte gNullScript
    .global gDataPtr_08E5F930
gDataPtr_08E5F930:
    .4byte gDataPtr_08E5F1B6
    .4byte gDataPtr_08E5F93C
    .4byte gNullScript
    .global gDataPtr_08E5F93C
gDataPtr_08E5F93C:
    .4byte gDataPtr_08E5F1BA
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5F948
gDataPtr_08E5F948:
    .4byte gDataPtr_08E5F257
    .4byte gDataPtr_08E5F954
    .4byte gNullScript
    .global gDataPtr_08E5F954
gDataPtr_08E5F954:
    .4byte gDataPtr_08E5F549
    .4byte gDataPtr_08E5F960
    .4byte gDataPtr_08E5F96C
    .global gDataPtr_08E5F960
gDataPtr_08E5F960:
    .4byte gDataPtr_08E5F54D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5F96C
gDataPtr_08E5F96C:
    .4byte gDataPtr_08E5F62A
    .4byte gNullScript
    .4byte gDataPtr_08E5F978
    .global gDataPtr_08E5F978
gDataPtr_08E5F978:
    .4byte gDataPtr_08E5F720
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5F984
gDataPtr_08E5F984:
    .4byte gDataPtr_08E5F724
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5F990
gDataPtr_08E5F990:
    .4byte gDataPtr_08E5F760
    .4byte gDataPtr_08E5F99C
    .4byte gDataPtr_08E5F9A8
    .global gDataPtr_08E5F99C
gDataPtr_08E5F99C:
    .4byte gDataPtr_08E5F7CE
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5F9A8
gDataPtr_08E5F9A8:
    .4byte gDataPtr_08E5F815
    .4byte gDataPtr_08E5F9B4
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E5F9B4
gDataPtr_08E5F9B4:
    .4byte gDataPtr_08E5F819
    .4byte gDataPtr_08F0404C
    .4byte gNullScript
    .global gDataPtr_08E5F9C0
gDataPtr_08E5F9C0:
    .incbin "baserom.gba", 0xE5F9C0, 0x30
    .global gDataPtr_08E5F9F0
gDataPtr_08E5F9F0:
    .4byte gDataPtr_08E5F9C0
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E5F9FC
gDataPtr_08E5F9FC:
    .incbin "baserom.gba", 0xE5F9FC, 0xE
    .global gDataPtr_08E5FA0A
gDataPtr_08E5FA0A:
    .incbin "baserom.gba", 0xE5FA0A, 0x331
    .global gDataPtr_08E5FD3B
gDataPtr_08E5FD3B:
    .incbin "baserom.gba", 0xE5FD3B, 0x41F
    .global gDataPtr_08E6015A
gDataPtr_08E6015A:
    .incbin "baserom.gba", 0xE6015A, 0x254
    .global gDataPtr_08E603AE
gDataPtr_08E603AE:
    .incbin "baserom.gba", 0xE603AE, 0x4C2
    .global gDataPtr_08E60870
gDataPtr_08E60870:
    .incbin "baserom.gba", 0xE60870, 0x12F
    .global gDataPtr_08E6099F
gDataPtr_08E6099F:
    .incbin "baserom.gba", 0xE6099F, 0x25F
    .global gDataPtr_08E60BFE
gDataPtr_08E60BFE:
    .incbin "baserom.gba", 0xE60BFE, 0xE80
    .global gDataPtr_08E61A7E
gDataPtr_08E61A7E:
    .incbin "baserom.gba", 0xE61A7E, 0x13A
    .global gDataPtr_08E61BB8
gDataPtr_08E61BB8:
    .incbin "baserom.gba", 0xE61BB8, 0x135
    .global gDataPtr_08E61CED
gDataPtr_08E61CED:
    .incbin "baserom.gba", 0xE61CED, 0x1D1
    .global gDataPtr_08E61EBE
gDataPtr_08E61EBE:
    .incbin "baserom.gba", 0xE61EBE, 0xD
    .global gDataPtr_08E61ECB
gDataPtr_08E61ECB:
    .incbin "baserom.gba", 0xE61ECB, 0x1BB
    .global gDataPtr_08E62086
gDataPtr_08E62086:
    .incbin "baserom.gba", 0xE62086, 0xCE
    .global gDataPtr_08E62154
gDataPtr_08E62154:
    .4byte gDataPtr_08E5F9FC
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E62160
gDataPtr_08E62160:
    .4byte gDataPtr_08E5FA0A
    .4byte gDataPtr_08E6216C
    .4byte gDataPtr_08E62178
    .global gDataPtr_08E6216C
gDataPtr_08E6216C:
    .4byte gDataPtr_08E5FD3B
    .4byte gDataPtr_08E62184
    .4byte gNullScript
    .global gDataPtr_08E62178
gDataPtr_08E62178:
    .4byte gDataPtr_08E6015A
    .4byte gDataPtr_08E62184
    .4byte gNullScript
    .global gDataPtr_08E62184
gDataPtr_08E62184:
    .4byte gDataPtr_08E603AE
    .4byte gDataPtr_08E62190
    .4byte gDataPtr_08E6219C
    .global gDataPtr_08E62190
gDataPtr_08E62190:
    .4byte gDataPtr_08E60870
    .4byte gDataPtr_08E621A8
    .4byte gNullScript
    .global gDataPtr_08E6219C
gDataPtr_08E6219C:
    .4byte gDataPtr_08E6099F
    .4byte gDataPtr_08E621A8
    .4byte gNullScript
    .global gDataPtr_08E621A8
gDataPtr_08E621A8:
    .4byte gDataPtr_08E60BFE
    .4byte gDataPtr_08E621B4
    .4byte gDataPtr_08E621C0
    .global gDataPtr_08E621B4
gDataPtr_08E621B4:
    .4byte gDataPtr_08E61A7E
    .4byte gDataPtr_08E621CC
    .4byte gNullScript
    .global gDataPtr_08E621C0
gDataPtr_08E621C0:
    .4byte gDataPtr_08E61BB8
    .4byte gDataPtr_08E621CC
    .4byte gNullScript
    .global gDataPtr_08E621CC
gDataPtr_08E621CC:
    .4byte gDataPtr_08E61CED
    .4byte gDataPtr_08E621D8
    .4byte gNullScript
    .global gDataPtr_08E621D8
gDataPtr_08E621D8:
    .4byte gDataPtr_08E61EBE
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E621E4
gDataPtr_08E621E4:
    .4byte gDataPtr_08E61ECB
    .4byte gDataPtr_08E621F0
    .4byte gNullScript
    .global gDataPtr_08E621F0
gDataPtr_08E621F0:
    .4byte gDataPtr_08E62086
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E621FC
gDataPtr_08E621FC:
    .incbin "baserom.gba", 0xE621FC, 0x1E3
    .global gDataPtr_08E623DF
gDataPtr_08E623DF:
    .incbin "baserom.gba", 0xE623DF, 0x4
    .global gDataPtr_08E623E3
gDataPtr_08E623E3:
    .incbin "baserom.gba", 0xE623E3, 0x175
    .global gDataPtr_08E62558
gDataPtr_08E62558:
    .incbin "baserom.gba", 0xE62558, 0x122
    .global gDataPtr_08E6267A
gDataPtr_08E6267A:
    .incbin "baserom.gba", 0xE6267A, 0x107
    .global gDataPtr_08E62781
gDataPtr_08E62781:
    .incbin "baserom.gba", 0xE62781, 0x4
    .global gDataPtr_08E62785
gDataPtr_08E62785:
    .incbin "baserom.gba", 0xE62785, 0x404
    .global gDataPtr_08E62B89
gDataPtr_08E62B89:
    .incbin "baserom.gba", 0xE62B89, 0xF8
    .global gDataPtr_08E62C81
gDataPtr_08E62C81:
    .incbin "baserom.gba", 0xE62C81, 0x280
    .global gDataPtr_08E62F01
gDataPtr_08E62F01:
    .incbin "baserom.gba", 0xE62F01, 0x4
    .global gDataPtr_08E62F05
gDataPtr_08E62F05:
    .incbin "baserom.gba", 0xE62F05, 0xEE
    .global gDataPtr_08E62FF3
gDataPtr_08E62FF3:
    .incbin "baserom.gba", 0xE62FF3, 0x113
    .global gDataPtr_08E63106
gDataPtr_08E63106:
    .incbin "baserom.gba", 0xE63106, 0x112
    .global gDataPtr_08E63218
gDataPtr_08E63218:
    .4byte gDataPtr_08E621FC
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E63224
gDataPtr_08E63224:
    .4byte gDataPtr_08E623DF
    .4byte gDataPtr_08E63230
    .4byte gDataPtr_08E63248
    .global gDataPtr_08E63230
gDataPtr_08E63230:
    .4byte gDataPtr_08E623E3
    .4byte gDataPtr_08E6323C
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E6323C
gDataPtr_08E6323C:
    .4byte gDataPtr_08E62558
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E63248
gDataPtr_08E63248:
    .4byte gDataPtr_08E6267A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E63254
gDataPtr_08E63254:
    .4byte gDataPtr_08E62781
    .4byte gDataPtr_08E63260
    .4byte gDataPtr_08E6326C
    .global gDataPtr_08E63260
gDataPtr_08E63260:
    .4byte gDataPtr_08E62785
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6326C
gDataPtr_08E6326C:
    .4byte gDataPtr_08E62B89
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E63278
gDataPtr_08E63278:
    .4byte gDataPtr_08E62C81
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E63284
gDataPtr_08E63284:
    .4byte gDataPtr_08E62F01
    .4byte gDataPtr_08E63290
    .4byte gDataPtr_08E632A8
    .global gDataPtr_08E63290
gDataPtr_08E63290:
    .4byte gDataPtr_08E62F05
    .4byte gDataPtr_08E6329C
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E6329C
gDataPtr_08E6329C:
    .4byte gDataPtr_08E62FF3
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E632A8
gDataPtr_08E632A8:
    .4byte gDataPtr_08E63106
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E632B4
gDataPtr_08E632B4:
    .incbin "baserom.gba", 0xE632B4, 0x4
    .global gDataPtr_08E632B8
gDataPtr_08E632B8:
    .incbin "baserom.gba", 0xE632B8, 0x4
    .global gDataPtr_08E632BC
gDataPtr_08E632BC:
    .incbin "baserom.gba", 0xE632BC, 0x1B2
    .global gDataPtr_08E6346E
gDataPtr_08E6346E:
    .incbin "baserom.gba", 0xE6346E, 0x2F9
    .global gDataPtr_08E63767
gDataPtr_08E63767:
    .incbin "baserom.gba", 0xE63767, 0xFA
    .global gDataPtr_08E63861
gDataPtr_08E63861:
    .incbin "baserom.gba", 0xE63861, 0x157
    .global gDataPtr_08E639B8
gDataPtr_08E639B8:
    .incbin "baserom.gba", 0xE639B8, 0x4
    .global gDataPtr_08E639BC
gDataPtr_08E639BC:
    .incbin "baserom.gba", 0xE639BC, 0x2BA
    .global gDataPtr_08E63C76
gDataPtr_08E63C76:
    .incbin "baserom.gba", 0xE63C76, 0xE4
    .global gDataPtr_08E63D5A
gDataPtr_08E63D5A:
    .incbin "baserom.gba", 0xE63D5A, 0x157
    .global gDataPtr_08E63EB1
gDataPtr_08E63EB1:
    .incbin "baserom.gba", 0xE63EB1, 0x4
    .global gDataPtr_08E63EB5
gDataPtr_08E63EB5:
    .incbin "baserom.gba", 0xE63EB5, 0x1B1
    .global gDataPtr_08E64066
gDataPtr_08E64066:
    .incbin "baserom.gba", 0xE64066, 0x166
    .global gDataPtr_08E641CC
gDataPtr_08E641CC:
    .incbin "baserom.gba", 0xE641CC, 0x120
    .global gDataPtr_08E642EC
gDataPtr_08E642EC:
    .4byte gDataPtr_08E632B4
    .4byte gDataPtr_08E64304
    .4byte gDataPtr_08E6431C
    .global gDataPtr_08E642F8
gDataPtr_08E642F8:
    .4byte gDataPtr_08E632B8
    .4byte gDataPtr_08E64304
    .4byte gDataPtr_08E64328
    .global gDataPtr_08E64304
gDataPtr_08E64304:
    .4byte gDataPtr_08E632BC
    .4byte gDataPtr_08E64310
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E64310
gDataPtr_08E64310:
    .4byte gDataPtr_08E6346E
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6431C
gDataPtr_08E6431C:
    .4byte gDataPtr_08E63767
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E64328
gDataPtr_08E64328:
    .4byte gDataPtr_08E63861
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E64334
gDataPtr_08E64334:
    .4byte gDataPtr_08E639B8
    .4byte gDataPtr_08E64340
    .4byte gDataPtr_08E6434C
    .global gDataPtr_08E64340
gDataPtr_08E64340:
    .4byte gDataPtr_08E639BC
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6434C
gDataPtr_08E6434C:
    .4byte gDataPtr_08E63C76
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E64358
gDataPtr_08E64358:
    .4byte gDataPtr_08E63D5A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E64364
gDataPtr_08E64364:
    .4byte gDataPtr_08E63EB1
    .4byte gDataPtr_08E64370
    .4byte gDataPtr_08E64388
    .global gDataPtr_08E64370
gDataPtr_08E64370:
    .4byte gDataPtr_08E63EB5
    .4byte gDataPtr_08E6437C
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E6437C
gDataPtr_08E6437C:
    .4byte gDataPtr_08E64066
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E64388
gDataPtr_08E64388:
    .4byte gDataPtr_08E641CC
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E64394
gDataPtr_08E64394:
    .incbin "baserom.gba", 0xE64394, 0x151
    .global gDataPtr_08E644E5
gDataPtr_08E644E5:
    .incbin "baserom.gba", 0xE644E5, 0x4
    .global gDataPtr_08E644E9
gDataPtr_08E644E9:
    .incbin "baserom.gba", 0xE644E9, 0x2F0
    .global gDataPtr_08E647D9
gDataPtr_08E647D9:
    .incbin "baserom.gba", 0xE647D9, 0x136
    .global gDataPtr_08E6490F
gDataPtr_08E6490F:
    .incbin "baserom.gba", 0xE6490F, 0x1AC
    .global gDataPtr_08E64ABB
gDataPtr_08E64ABB:
    .incbin "baserom.gba", 0xE64ABB, 0x192
    .global gDataPtr_08E64C4D
gDataPtr_08E64C4D:
    .incbin "baserom.gba", 0xE64C4D, 0x114
    .global gDataPtr_08E64D61
gDataPtr_08E64D61:
    .incbin "baserom.gba", 0xE64D61, 0x1B4
    .global gDataPtr_08E64F15
gDataPtr_08E64F15:
    .incbin "baserom.gba", 0xE64F15, 0x4
    .global gDataPtr_08E64F19
gDataPtr_08E64F19:
    .incbin "baserom.gba", 0xE64F19, 0x16C
    .global gDataPtr_08E65085
gDataPtr_08E65085:
    .incbin "baserom.gba", 0xE65085, 0x1B4
    .global gDataPtr_08E65239
gDataPtr_08E65239:
    .incbin "baserom.gba", 0xE65239, 0xD2
    .global gDataPtr_08E6530B
gDataPtr_08E6530B:
    .incbin "baserom.gba", 0xE6530B, 0x1036
    .global gDataPtr_08E66341
gDataPtr_08E66341:
    .incbin "baserom.gba", 0xE66341, 0x226
    .global gDataPtr_08E66567
gDataPtr_08E66567:
    .incbin "baserom.gba", 0xE66567, 0xE4
    .global gDataPtr_08E6664B
gDataPtr_08E6664B:
    .incbin "baserom.gba", 0xE6664B, 0x4
    .global gDataPtr_08E6664F
gDataPtr_08E6664F:
    .incbin "baserom.gba", 0xE6664F, 0x4
    .global gDataPtr_08E66653
gDataPtr_08E66653:
    .incbin "baserom.gba", 0xE66653, 0x4
    .global gDataPtr_08E66657
gDataPtr_08E66657:
    .incbin "baserom.gba", 0xE66657, 0xB3
    .global gDataPtr_08E6670A
gDataPtr_08E6670A:
    .incbin "baserom.gba", 0xE6670A, 0x12A
    .global gDataPtr_08E66834
gDataPtr_08E66834:
    .incbin "baserom.gba", 0xE66834, 0x140
    .global gDataPtr_08E66974
gDataPtr_08E66974:
    .incbin "baserom.gba", 0xE66974, 0x166
    .global gDataPtr_08E66ADA
gDataPtr_08E66ADA:
    .incbin "baserom.gba", 0xE66ADA, 0x1C5
    .global gDataPtr_08E66C9F
gDataPtr_08E66C9F:
    .incbin "baserom.gba", 0xE66C9F, 0x4
    .global gDataPtr_08E66CA3
gDataPtr_08E66CA3:
    .incbin "baserom.gba", 0xE66CA3, 0x4
    .global gDataPtr_08E66CA7
gDataPtr_08E66CA7:
    .incbin "baserom.gba", 0xE66CA7, 0x13B
    .global gDataPtr_08E66DE2
gDataPtr_08E66DE2:
    .incbin "baserom.gba", 0xE66DE2, 0x11E
    .global gDataPtr_08E66F00
gDataPtr_08E66F00:
    .incbin "baserom.gba", 0xE66F00, 0x1BD
    .global gDataPtr_08E670BD
gDataPtr_08E670BD:
    .incbin "baserom.gba", 0xE670BD, 0x128
    .global gDataPtr_08E671E5
gDataPtr_08E671E5:
    .incbin "baserom.gba", 0xE671E5, 0x344
    .global gDataPtr_08E67529
gDataPtr_08E67529:
    .incbin "baserom.gba", 0xE67529, 0x695
    .global gDataPtr_08E67BBE
gDataPtr_08E67BBE:
    .incbin "baserom.gba", 0xE67BBE, 0x34E
    .global gDataPtr_08E67F0C
gDataPtr_08E67F0C:
    .incbin "baserom.gba", 0xE67F0C, 0x29E
    .global gDataPtr_08E681AA
gDataPtr_08E681AA:
    .incbin "baserom.gba", 0xE681AA, 0x4
    .global gDataPtr_08E681AE
gDataPtr_08E681AE:
    .incbin "baserom.gba", 0xE681AE, 0x51B
    .global gDataPtr_08E686C9
gDataPtr_08E686C9:
    .incbin "baserom.gba", 0xE686C9, 0x1D0
    .global gDataPtr_08E68899
gDataPtr_08E68899:
    .incbin "baserom.gba", 0xE68899, 0x4
    .global gDataPtr_08E6889D
gDataPtr_08E6889D:
    .incbin "baserom.gba", 0xE6889D, 0x530
    .global gDataPtr_08E68DCD
gDataPtr_08E68DCD:
    .incbin "baserom.gba", 0xE68DCD, 0x293
    .global gDataPtr_08E69060
gDataPtr_08E69060:
    .incbin "baserom.gba", 0xE69060, 0x20FA
    .global gDataPtr_08E6B15A
gDataPtr_08E6B15A:
    .incbin "baserom.gba", 0xE6B15A, 0x4
    .global gDataPtr_08E6B15E
gDataPtr_08E6B15E:
    .incbin "baserom.gba", 0xE6B15E, 0x169
    .global gDataPtr_08E6B2C7
gDataPtr_08E6B2C7:
    .incbin "baserom.gba", 0xE6B2C7, 0x153E
    .global gDataPtr_08E6C805
gDataPtr_08E6C805:
    .incbin "baserom.gba", 0xE6C805, 0x8FD
    .global gDataPtr_08E6D102
gDataPtr_08E6D102:
    .incbin "baserom.gba", 0xE6D102, 0xDFD
    .global gDataPtr_08E6DEFF
gDataPtr_08E6DEFF:
    .incbin "baserom.gba", 0xE6DEFF, 0x45C
    .global gDataPtr_08E6E35B
gDataPtr_08E6E35B:
    .incbin "baserom.gba", 0xE6E35B, 0x2D9
    .global gDataPtr_08E6E634
gDataPtr_08E6E634:
    .incbin "baserom.gba", 0xE6E634, 0xE8
    .global gDataPtr_08E6E71C
gDataPtr_08E6E71C:
    .incbin "baserom.gba", 0xE6E71C, 0x2E3
    .global gDataPtr_08E6E9FF
gDataPtr_08E6E9FF:
    .incbin "baserom.gba", 0xE6E9FF, 0x16C
    .global gDataPtr_08E6EB6B
gDataPtr_08E6EB6B:
    .incbin "baserom.gba", 0xE6EB6B, 0x1B6
    .global gDataPtr_08E6ED21
gDataPtr_08E6ED21:
    .incbin "baserom.gba", 0xE6ED21, 0x243
    .global gDataPtr_08E6EF64
gDataPtr_08E6EF64:
    .4byte gDataPtr_08E64394
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6EF70
gDataPtr_08E6EF70:
    .4byte gDataPtr_08E644E5
    .4byte gDataPtr_08E6EF7C
    .4byte gDataPtr_08E6EF94
    .global gDataPtr_08E6EF7C
gDataPtr_08E6EF7C:
    .4byte gDataPtr_08E644E9
    .4byte gDataPtr_08E6EF88
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E6EF88
gDataPtr_08E6EF88:
    .4byte gDataPtr_08E647D9
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6EF94
gDataPtr_08E6EF94:
    .4byte gDataPtr_08E6490F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6EFA0
gDataPtr_08E6EFA0:
    .4byte gDataPtr_08E64ABB
    .4byte gDataPtr_08E6EFAC
    .4byte gDataPtr_08E6EFB8
    .global gDataPtr_08E6EFAC
gDataPtr_08E6EFAC:
    .4byte gDataPtr_08E64C4D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6EFB8
gDataPtr_08E6EFB8:
    .4byte gDataPtr_08E64D61
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6EFC4
gDataPtr_08E6EFC4:
    .4byte gDataPtr_08E64F15
    .4byte gDataPtr_08E6EFD0
    .4byte gDataPtr_08E6EFE8
    .global gDataPtr_08E6EFD0
gDataPtr_08E6EFD0:
    .4byte gDataPtr_08E64F19
    .4byte gDataPtr_08E6EFDC
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E6EFDC
gDataPtr_08E6EFDC:
    .4byte gDataPtr_08E65085
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6EFE8
gDataPtr_08E6EFE8:
    .4byte gDataPtr_08E65239
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6EFF4
gDataPtr_08E6EFF4:
    .4byte gDataPtr_08E6530B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6F000
gDataPtr_08E6F000:
    .4byte gDataPtr_08E66341
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6F00C
gDataPtr_08E6F00C:
    .4byte gDataPtr_08E66567
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6F018
gDataPtr_08E6F018:
    .4byte gDataPtr_08E6664B
    .4byte gDataPtr_08E6F03C
    .4byte gDataPtr_08E6F054
    .global gDataPtr_08E6F024
gDataPtr_08E6F024:
    .4byte gDataPtr_08E6664F
    .4byte gDataPtr_08E6F018
    .4byte gDataPtr_08E6F06C
    .global gDataPtr_08E6F030
gDataPtr_08E6F030:
    .4byte gDataPtr_08E66653
    .4byte gDataPtr_08E6F048
    .4byte gDataPtr_08E6F060
    .global gDataPtr_08E6F03C
gDataPtr_08E6F03C:
    .4byte gDataPtr_08E66657
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6F048
gDataPtr_08E6F048:
    .4byte gDataPtr_08E6670A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6F054
gDataPtr_08E6F054:
    .4byte gDataPtr_08E66834
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6F060
gDataPtr_08E6F060:
    .4byte gDataPtr_08E66974
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6F06C
gDataPtr_08E6F06C:
    .4byte gDataPtr_08E66ADA
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6F078
gDataPtr_08E6F078:
    .4byte gDataPtr_08E66C9F
    .4byte gDataPtr_08E6F090
    .4byte gDataPtr_08E6F0A8
    .global gDataPtr_08E6F084
gDataPtr_08E6F084:
    .4byte gDataPtr_08E66CA3
    .4byte gDataPtr_08E6F078
    .4byte gDataPtr_08E6F0B4
    .global gDataPtr_08E6F090
gDataPtr_08E6F090:
    .4byte gDataPtr_08E66CA7
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6F09C
gDataPtr_08E6F09C:
    .4byte gDataPtr_08E66DE2
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6F0A8
gDataPtr_08E6F0A8:
    .4byte gDataPtr_08E66F00
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6F0B4
gDataPtr_08E6F0B4:
    .4byte gDataPtr_08E670BD
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6F0C0
gDataPtr_08E6F0C0:
    .4byte gDataPtr_08E671E5
    .4byte gDataPtr_08E6F0CC
    .4byte gDataPtr_08E6F0D8
    .global gDataPtr_08E6F0CC
gDataPtr_08E6F0CC:
    .4byte gDataPtr_08E67529
    .4byte gDataPtr_08E6F0E4
    .4byte gNullScript
    .global gDataPtr_08E6F0D8
gDataPtr_08E6F0D8:
    .4byte gDataPtr_08E67BBE
    .4byte gDataPtr_08E6F0E4
    .4byte gNullScript
    .global gDataPtr_08E6F0E4
gDataPtr_08E6F0E4:
    .4byte gDataPtr_08E67F0C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6F0F0
gDataPtr_08E6F0F0:
    .4byte gDataPtr_08E681AA
    .4byte gDataPtr_08E6F0FC
    .4byte gDataPtr_08E6F108
    .global gDataPtr_08E6F0FC
gDataPtr_08E6F0FC:
    .4byte gDataPtr_08E681AE
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6F108
gDataPtr_08E6F108:
    .4byte gDataPtr_08E686C9
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6F114
gDataPtr_08E6F114:
    .4byte gDataPtr_08E68899
    .4byte gDataPtr_08E6F120
    .4byte gDataPtr_08E6F12C
    .global gDataPtr_08E6F120
gDataPtr_08E6F120:
    .4byte gDataPtr_08E6889D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6F12C
gDataPtr_08E6F12C:
    .4byte gDataPtr_08E68DCD
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6F138
gDataPtr_08E6F138:
    .4byte gDataPtr_08E69060
    .4byte gDataPtr_08E6F144
    .4byte gDataPtr_08E6F150
    .global gDataPtr_08E6F144
gDataPtr_08E6F144:
    .4byte gDataPtr_08E6B15A
    .4byte gDataPtr_08E6F15C
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E6F150
gDataPtr_08E6F150:
    .4byte gDataPtr_08E6B15E
    .4byte gDataPtr_08E6F15C
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E6F15C
gDataPtr_08E6F15C:
    .4byte gDataPtr_08E6B2C7
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6F168
gDataPtr_08E6F168:
    .4byte gDataPtr_08E6C805
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6F174
gDataPtr_08E6F174:
    .4byte gDataPtr_08E6D102
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6F180
gDataPtr_08E6F180:
    .4byte gDataPtr_08E6DEFF
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6F18C
gDataPtr_08E6F18C:
    .4byte gDataPtr_08E6E35B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6F198
gDataPtr_08E6F198:
    .4byte gDataPtr_08E6E634
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6F1A4
gDataPtr_08E6F1A4:
    .4byte gDataPtr_08E6E71C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6F1B0
gDataPtr_08E6F1B0:
    .4byte gDataPtr_08E6E9FF
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6F1BC
gDataPtr_08E6F1BC:
    .4byte gDataPtr_08E6EB6B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6F1C8
gDataPtr_08E6F1C8:
    .4byte gDataPtr_08E6ED21
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E6F1D4
gDataPtr_08E6F1D4:
    .incbin "baserom.gba", 0xE6F1D4, 0xEE3
    .global gDataPtr_08E700B7
gDataPtr_08E700B7:
    .incbin "baserom.gba", 0xE700B7, 0xEE
    .global gDataPtr_08E701A5
gDataPtr_08E701A5:
    .incbin "baserom.gba", 0xE701A5, 0xC9
    .global gDataPtr_08E7026E
gDataPtr_08E7026E:
    .incbin "baserom.gba", 0xE7026E, 0xD7
    .global gDataPtr_08E70345
gDataPtr_08E70345:
    .incbin "baserom.gba", 0xE70345, 0xFF
    .global gDataPtr_08E70444
gDataPtr_08E70444:
    .incbin "baserom.gba", 0xE70444, 0x2C9
    .global gDataPtr_08E7070D
gDataPtr_08E7070D:
    .incbin "baserom.gba", 0xE7070D, 0x1EA
    .global gDataPtr_08E708F7
gDataPtr_08E708F7:
    .incbin "baserom.gba", 0xE708F7, 0xB6
    .global gDataPtr_08E709AD
gDataPtr_08E709AD:
    .incbin "baserom.gba", 0xE709AD, 0x7F
    .global gDataPtr_08E70A2C
gDataPtr_08E70A2C:
    .incbin "baserom.gba", 0xE70A2C, 0x19E
    .global gDataPtr_08E70BCA
gDataPtr_08E70BCA:
    .incbin "baserom.gba", 0xE70BCA, 0x17B
    .global gDataPtr_08E70D45
gDataPtr_08E70D45:
    .incbin "baserom.gba", 0xE70D45, 0xB8
    .global gDataPtr_08E70DFD
gDataPtr_08E70DFD:
    .incbin "baserom.gba", 0xE70DFD, 0xB1
    .global gDataPtr_08E70EAE
gDataPtr_08E70EAE:
    .incbin "baserom.gba", 0xE70EAE, 0x19E
    .global gDataPtr_08E7104C
gDataPtr_08E7104C:
    .incbin "baserom.gba", 0xE7104C, 0x19E
    .global gDataPtr_08E711EA
gDataPtr_08E711EA:
    .incbin "baserom.gba", 0xE711EA, 0x14F
    .global gDataPtr_08E71339
gDataPtr_08E71339:
    .incbin "baserom.gba", 0xE71339, 0x12B
    .global gDataPtr_08E71464
gDataPtr_08E71464:
    .incbin "baserom.gba", 0xE71464, 0x22B
    .global gDataPtr_08E7168F
gDataPtr_08E7168F:
    .incbin "baserom.gba", 0xE7168F, 0x4
    .global gDataPtr_08E71693
gDataPtr_08E71693:
    .incbin "baserom.gba", 0xE71693, 0xD
    .global gDataPtr_08E716A0
gDataPtr_08E716A0:
    .4byte gDataPtr_08E6F1D4
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E716AC
gDataPtr_08E716AC:
    .4byte gDataPtr_08E700B7
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E716B8
gDataPtr_08E716B8:
    .4byte gDataPtr_08E701A5
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E716C4
gDataPtr_08E716C4:
    .4byte gDataPtr_08E7026E
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E716D0
gDataPtr_08E716D0:
    .4byte gDataPtr_08E70345
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E716DC
gDataPtr_08E716DC:
    .4byte gDataPtr_08E70444
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E716E8
gDataPtr_08E716E8:
    .4byte gDataPtr_08E7070D
    .4byte gDataPtr_08E716F4
    .4byte gDataPtr_08E71700
    .global gDataPtr_08E716F4
gDataPtr_08E716F4:
    .4byte gDataPtr_08E708F7
    .4byte gDataPtr_08E7170C
    .4byte gDataPtr_08E71718
    .global gDataPtr_08E71700
gDataPtr_08E71700:
    .4byte gDataPtr_08E709AD
    .4byte gDataPtr_08E71724
    .4byte gDataPtr_08E71730
    .global gDataPtr_08E7170C
gDataPtr_08E7170C:
    .4byte gDataPtr_08E70A2C
    .4byte gDataPtr_08E71754
    .4byte gDataPtr_08E71778
    .global gDataPtr_08E71718
gDataPtr_08E71718:
    .4byte gDataPtr_08E70BCA
    .4byte gDataPtr_08E716F4
    .4byte gDataPtr_08E71700
    .global gDataPtr_08E71724
gDataPtr_08E71724:
    .4byte gDataPtr_08E70D45
    .4byte gDataPtr_08E7173C
    .4byte gDataPtr_08E71718
    .global gDataPtr_08E71730
gDataPtr_08E71730:
    .4byte gDataPtr_08E70DFD
    .4byte gDataPtr_08E71748
    .4byte gDataPtr_08E71718
    .global gDataPtr_08E7173C
gDataPtr_08E7173C:
    .4byte gDataPtr_08E70EAE
    .4byte gDataPtr_08E71754
    .4byte gDataPtr_08E71778
    .global gDataPtr_08E71748
gDataPtr_08E71748:
    .4byte gDataPtr_08E7104C
    .4byte gDataPtr_08E71754
    .4byte gDataPtr_08E71778
    .global gDataPtr_08E71754
gDataPtr_08E71754:
    .4byte gDataPtr_08E711EA
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E71760
gDataPtr_08E71760:
    .4byte gDataPtr_08E71339
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7176C
gDataPtr_08E7176C:
    .4byte gDataPtr_08E71464
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E71778
gDataPtr_08E71778:
    .4byte gDataPtr_08E7168F
    .4byte gDataPtr_08E71784
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E71784
gDataPtr_08E71784:
    .4byte gDataPtr_08E71693
    .4byte gDataPtr_08F0404C
    .4byte gNullScript
    .global gDataPtr_08E71790
gDataPtr_08E71790:
    .incbin "baserom.gba", 0xE71790, 0xE8
    .global gDataPtr_08E71878
gDataPtr_08E71878:
    .incbin "baserom.gba", 0xE71878, 0x233
    .global gDataPtr_08E71AAB
gDataPtr_08E71AAB:
    .incbin "baserom.gba", 0xE71AAB, 0x4
    .global gDataPtr_08E71AAF
gDataPtr_08E71AAF:
    .incbin "baserom.gba", 0xE71AAF, 0x11D
    .global gDataPtr_08E71BCC
gDataPtr_08E71BCC:
    .incbin "baserom.gba", 0xE71BCC, 0x18B
    .global gDataPtr_08E71D57
gDataPtr_08E71D57:
    .incbin "baserom.gba", 0xE71D57, 0x11E
    .global gDataPtr_08E71E75
gDataPtr_08E71E75:
    .incbin "baserom.gba", 0xE71E75, 0x35E
    .global gDataPtr_08E721D3
gDataPtr_08E721D3:
    .incbin "baserom.gba", 0xE721D3, 0x153
    .global gDataPtr_08E72326
gDataPtr_08E72326:
    .incbin "baserom.gba", 0xE72326, 0xBA
    .global gDataPtr_08E723E0
gDataPtr_08E723E0:
    .incbin "baserom.gba", 0xE723E0, 0xA0
    .global gDataPtr_08E72480
gDataPtr_08E72480:
    .incbin "baserom.gba", 0xE72480, 0x2D8
    .global gDataPtr_08E72758
gDataPtr_08E72758:
    .incbin "baserom.gba", 0xE72758, 0x206
    .global gDataPtr_08E7295E
gDataPtr_08E7295E:
    .incbin "baserom.gba", 0xE7295E, 0x2A7
    .global gDataPtr_08E72C05
gDataPtr_08E72C05:
    .incbin "baserom.gba", 0xE72C05, 0x4
    .global gDataPtr_08E72C09
gDataPtr_08E72C09:
    .incbin "baserom.gba", 0xE72C09, 0x14
    .global gDataPtr_08E72C1D
gDataPtr_08E72C1D:
    .incbin "baserom.gba", 0xE72C1D, 0x159
    .global gDataPtr_08E72D76
gDataPtr_08E72D76:
    .incbin "baserom.gba", 0xE72D76, 0x181
    .global gDataPtr_08E72EF7
gDataPtr_08E72EF7:
    .incbin "baserom.gba", 0xE72EF7, 0x4
    .global gDataPtr_08E72EFB
gDataPtr_08E72EFB:
    .incbin "baserom.gba", 0xE72EFB, 0x11B
    .global gDataPtr_08E73016
gDataPtr_08E73016:
    .incbin "baserom.gba", 0xE73016, 0x11B
    .global gDataPtr_08E73131
gDataPtr_08E73131:
    .incbin "baserom.gba", 0xE73131, 0xFA
    .global gDataPtr_08E7322B
gDataPtr_08E7322B:
    .incbin "baserom.gba", 0xE7322B, 0x41
    .global gDataPtr_08E7326C
gDataPtr_08E7326C:
    .incbin "baserom.gba", 0xE7326C, 0x1FF
    .global gDataPtr_08E7346B
gDataPtr_08E7346B:
    .incbin "baserom.gba", 0xE7346B, 0x1DA
    .global gDataPtr_08E73645
gDataPtr_08E73645:
    .incbin "baserom.gba", 0xE73645, 0xC3
    .global gDataPtr_08E73708
gDataPtr_08E73708:
    .incbin "baserom.gba", 0xE73708, 0xDD
    .global gDataPtr_08E737E5
gDataPtr_08E737E5:
    .incbin "baserom.gba", 0xE737E5, 0x11F
    .global gDataPtr_08E73904
gDataPtr_08E73904:
    .incbin "baserom.gba", 0xE73904, 0x2F9
    .global gDataPtr_08E73BFD
gDataPtr_08E73BFD:
    .incbin "baserom.gba", 0xE73BFD, 0xD0
    .global gDataPtr_08E73CCD
gDataPtr_08E73CCD:
    .incbin "baserom.gba", 0xE73CCD, 0x2BF
    .global gDataPtr_08E73F8C
gDataPtr_08E73F8C:
    .incbin "baserom.gba", 0xE73F8C, 0xF4
    .global gDataPtr_08E74080
gDataPtr_08E74080:
    .incbin "baserom.gba", 0xE74080, 0x91
    .global gDataPtr_08E74111
gDataPtr_08E74111:
    .incbin "baserom.gba", 0xE74111, 0x4
    .global gDataPtr_08E74115
gDataPtr_08E74115:
    .incbin "baserom.gba", 0xE74115, 0x4
    .global gDataPtr_08E74119
gDataPtr_08E74119:
    .incbin "baserom.gba", 0xE74119, 0xD4
    .global gDataPtr_08E741ED
gDataPtr_08E741ED:
    .incbin "baserom.gba", 0xE741ED, 0x10
    .global gDataPtr_08E741FD
gDataPtr_08E741FD:
    .incbin "baserom.gba", 0xE741FD, 0x523
    .global gDataPtr_08E74720
gDataPtr_08E74720:
    .incbin "baserom.gba", 0xE74720, 0x733
    .global gDataPtr_08E74E53
gDataPtr_08E74E53:
    .incbin "baserom.gba", 0xE74E53, 0xEC
    .global gDataPtr_08E74F3F
gDataPtr_08E74F3F:
    .incbin "baserom.gba", 0xE74F3F, 0x57F
    .global gDataPtr_08E754BE
gDataPtr_08E754BE:
    .incbin "baserom.gba", 0xE754BE, 0xD4
    .global gDataPtr_08E75592
gDataPtr_08E75592:
    .incbin "baserom.gba", 0xE75592, 0x37F
    .global gDataPtr_08E75911
gDataPtr_08E75911:
    .incbin "baserom.gba", 0xE75911, 0x125
    .global gDataPtr_08E75A36
gDataPtr_08E75A36:
    .incbin "baserom.gba", 0xE75A36, 0x229
    .global gDataPtr_08E75C5F
gDataPtr_08E75C5F:
    .incbin "baserom.gba", 0xE75C5F, 0x1FE
    .global gDataPtr_08E75E5D
gDataPtr_08E75E5D:
    .incbin "baserom.gba", 0xE75E5D, 0x2B6
    .global gDataPtr_08E76113
gDataPtr_08E76113:
    .incbin "baserom.gba", 0xE76113, 0x385
    .global gDataPtr_08E76498
gDataPtr_08E76498:
    .incbin "baserom.gba", 0xE76498, 0x385
    .global gDataPtr_08E7681D
gDataPtr_08E7681D:
    .incbin "baserom.gba", 0xE7681D, 0x7
    .global gDataPtr_08E76824
gDataPtr_08E76824:
    .incbin "baserom.gba", 0xE76824, 0x7
    .global gDataPtr_08E7682B
gDataPtr_08E7682B:
    .incbin "baserom.gba", 0xE7682B, 0x592
    .global gDataPtr_08E76DBD
gDataPtr_08E76DBD:
    .incbin "baserom.gba", 0xE76DBD, 0x592
    .global gDataPtr_08E7734F
gDataPtr_08E7734F:
    .incbin "baserom.gba", 0xE7734F, 0x7
    .global gDataPtr_08E77356
gDataPtr_08E77356:
    .incbin "baserom.gba", 0xE77356, 0xA
    .global gDataPtr_08E77360
gDataPtr_08E77360:
    .4byte gDataPtr_08E71790
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7736C
gDataPtr_08E7736C:
    .4byte gDataPtr_08E71878
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E77378
gDataPtr_08E77378:
    .4byte gDataPtr_08E71AAB
    .4byte gDataPtr_08E77384
    .4byte gDataPtr_08E7739C
    .global gDataPtr_08E77384
gDataPtr_08E77384:
    .4byte gDataPtr_08E71AAF
    .4byte gDataPtr_08E77390
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E77390
gDataPtr_08E77390:
    .4byte gDataPtr_08E71BCC
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7739C
gDataPtr_08E7739C:
    .4byte gDataPtr_08E71D57
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E773A8
gDataPtr_08E773A8:
    .4byte gDataPtr_08E71E75
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E773B4
gDataPtr_08E773B4:
    .4byte gDataPtr_08E721D3
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E773C0
gDataPtr_08E773C0:
    .4byte gDataPtr_08E72326
    .4byte gDataPtr_08E773D8
    .4byte gDataPtr_08E773F0
    .global gDataPtr_08E773CC
gDataPtr_08E773CC:
    .4byte gDataPtr_08E723E0
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E773D8
gDataPtr_08E773D8:
    .4byte gDataPtr_08E72480
    .4byte gDataPtr_08E773FC
    .4byte gNullScript
    .global gDataPtr_08E773E4
gDataPtr_08E773E4:
    .4byte gDataPtr_08E72758
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E773F0
gDataPtr_08E773F0:
    .4byte gDataPtr_08E7295E
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E773FC
gDataPtr_08E773FC:
    .4byte gDataPtr_08E72C05
    .4byte gDataPtr_08E77408
    .4byte gNullScript
    .global gDataPtr_08E77408
gDataPtr_08E77408:
    .4byte gDataPtr_08E72C09
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E77414
gDataPtr_08E77414:
    .4byte gDataPtr_08E72C1D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E77420
gDataPtr_08E77420:
    .4byte gDataPtr_08E72D76
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7742C
gDataPtr_08E7742C:
    .4byte gDataPtr_08E72EF7
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E77438
gDataPtr_08E77438:
    .4byte gDataPtr_08E72EFB
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E77444
gDataPtr_08E77444:
    .4byte gDataPtr_08E73016
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E77450
gDataPtr_08E77450:
    .4byte gDataPtr_08E73131
    .4byte gDataPtr_08E7745C
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E7745C
gDataPtr_08E7745C:
    .4byte gDataPtr_08E7322B
    .4byte gDataPtr_08E77468
    .4byte gNullScript
    .global gDataPtr_08E77468
gDataPtr_08E77468:
    .4byte gDataPtr_08E7326C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E77474
gDataPtr_08E77474:
    .4byte gDataPtr_08E7346B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E77480
gDataPtr_08E77480:
    .4byte gDataPtr_08E73645
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7748C
gDataPtr_08E7748C:
    .4byte gDataPtr_08E73708
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E77498
gDataPtr_08E77498:
    .4byte gDataPtr_08E737E5
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E774A4
gDataPtr_08E774A4:
    .4byte gDataPtr_08E73904
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E774B0
gDataPtr_08E774B0:
    .4byte gDataPtr_08E73BFD
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E774BC
gDataPtr_08E774BC:
    .4byte gDataPtr_08E73CCD
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E774C8
gDataPtr_08E774C8:
    .4byte gDataPtr_08E73F8C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E774D4
gDataPtr_08E774D4:
    .4byte gDataPtr_08E74080
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E774E0
gDataPtr_08E774E0:
    .4byte gDataPtr_08E74111
    .4byte gDataPtr_08E77360
    .4byte gNullScript
    .global gDataPtr_08E774EC
gDataPtr_08E774EC:
    .4byte gDataPtr_08E74115
    .4byte gDataPtr_08E774F8
    .4byte gNullScript
    .global gDataPtr_08E774F8
gDataPtr_08E774F8:
    .4byte gDataPtr_08E74119
    .4byte gDataPtr_08E77504
    .4byte gDataPtr_08E7757C
    .global gDataPtr_08E77504
gDataPtr_08E77504:
    .4byte gDataPtr_08E741ED
    .4byte gDataPtr_08E77510
    .4byte gNullScript
    .global gDataPtr_08E77510
gDataPtr_08E77510:
    .4byte gDataPtr_08E741FD
    .4byte gDataPtr_08E7751C
    .4byte gNullScript
    .global gDataPtr_08E7751C
gDataPtr_08E7751C:
    .4byte gDataPtr_08E74720
    .4byte gDataPtr_08E77528
    .4byte gDataPtr_08E77540
    .global gDataPtr_08E77528
gDataPtr_08E77528:
    .4byte gDataPtr_08E74E53
    .4byte gDataPtr_08E77534
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E77534
gDataPtr_08E77534:
    .4byte gDataPtr_08E74F3F
    .4byte gDataPtr_08E77558
    .4byte gNullScript
    .global gDataPtr_08E77540
gDataPtr_08E77540:
    .4byte gDataPtr_08E754BE
    .4byte gDataPtr_08E7754C
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E7754C
gDataPtr_08E7754C:
    .4byte gDataPtr_08E75592
    .4byte gDataPtr_08E77558
    .4byte gNullScript
    .global gDataPtr_08E77558
gDataPtr_08E77558:
    .4byte gDataPtr_08E75911
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E77564
gDataPtr_08E77564:
    .4byte gDataPtr_08E75A36
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E77570
gDataPtr_08E77570:
    .4byte gDataPtr_08E75C5F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7757C
gDataPtr_08E7757C:
    .4byte gDataPtr_08E75E5D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E77588
gDataPtr_08E77588:
    .4byte gDataPtr_08E76113
    .4byte gDataPtr_08E775A0
    .4byte gDataPtr_08E775AC
    .global gDataPtr_08E77594
gDataPtr_08E77594:
    .4byte gDataPtr_08E76498
    .4byte gDataPtr_08E775A0
    .4byte gDataPtr_08E775AC
    .global gDataPtr_08E775A0
gDataPtr_08E775A0:
    .4byte gDataPtr_08E7681D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E775AC
gDataPtr_08E775AC:
    .4byte gDataPtr_08E76824
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E775B8
gDataPtr_08E775B8:
    .4byte gDataPtr_08E7682B
    .4byte gDataPtr_08E775D0
    .4byte gDataPtr_08E775DC
    .global gDataPtr_08E775C4
gDataPtr_08E775C4:
    .4byte gDataPtr_08E76DBD
    .4byte gDataPtr_08E775D0
    .4byte gDataPtr_08E775DC
    .global gDataPtr_08E775D0
gDataPtr_08E775D0:
    .4byte gDataPtr_08E7734F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E775DC
gDataPtr_08E775DC:
    .4byte gDataPtr_08E77356
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E775E8
gDataPtr_08E775E8:
    .incbin "baserom.gba", 0xE775E8, 0x275
    .global gDataPtr_08E7785D
gDataPtr_08E7785D:
    .incbin "baserom.gba", 0xE7785D, 0x2AB
    .global gDataPtr_08E77B08
gDataPtr_08E77B08:
    .incbin "baserom.gba", 0xE77B08, 0x2A0
    .global gDataPtr_08E77DA8
gDataPtr_08E77DA8:
    .incbin "baserom.gba", 0xE77DA8, 0x4
    .global gDataPtr_08E77DAC
gDataPtr_08E77DAC:
    .incbin "baserom.gba", 0xE77DAC, 0x4
    .global gDataPtr_08E77DB0
gDataPtr_08E77DB0:
    .incbin "baserom.gba", 0xE77DB0, 0x182
    .global gDataPtr_08E77F32
gDataPtr_08E77F32:
    .incbin "baserom.gba", 0xE77F32, 0x116
    .global gDataPtr_08E78048
gDataPtr_08E78048:
    .incbin "baserom.gba", 0xE78048, 0x16F
    .global gDataPtr_08E781B7
gDataPtr_08E781B7:
    .incbin "baserom.gba", 0xE781B7, 0x110
    .global gDataPtr_08E782C7
gDataPtr_08E782C7:
    .incbin "baserom.gba", 0xE782C7, 0xF6
    .global gDataPtr_08E783BD
gDataPtr_08E783BD:
    .incbin "baserom.gba", 0xE783BD, 0x4
    .global gDataPtr_08E783C1
gDataPtr_08E783C1:
    .incbin "baserom.gba", 0xE783C1, 0x227
    .global gDataPtr_08E785E8
gDataPtr_08E785E8:
    .incbin "baserom.gba", 0xE785E8, 0x115
    .global gDataPtr_08E786FD
gDataPtr_08E786FD:
    .incbin "baserom.gba", 0xE786FD, 0xD0
    .global gDataPtr_08E787CD
gDataPtr_08E787CD:
    .incbin "baserom.gba", 0xE787CD, 0x4
    .global gDataPtr_08E787D1
gDataPtr_08E787D1:
    .incbin "baserom.gba", 0xE787D1, 0x188
    .global gDataPtr_08E78959
gDataPtr_08E78959:
    .incbin "baserom.gba", 0xE78959, 0x123
    .global gDataPtr_08E78A7C
gDataPtr_08E78A7C:
    .incbin "baserom.gba", 0xE78A7C, 0x10B
    .global gDataPtr_08E78B87
gDataPtr_08E78B87:
    .incbin "baserom.gba", 0xE78B87, 0x8F
    .global gDataPtr_08E78C16
gDataPtr_08E78C16:
    .incbin "baserom.gba", 0xE78C16, 0x224
    .global gDataPtr_08E78E3A
gDataPtr_08E78E3A:
    .incbin "baserom.gba", 0xE78E3A, 0x4
    .global gDataPtr_08E78E3E
gDataPtr_08E78E3E:
    .incbin "baserom.gba", 0xE78E3E, 0x62
    .global gDataPtr_08E78EA0
gDataPtr_08E78EA0:
    .incbin "baserom.gba", 0xE78EA0, 0xF9
    .global gDataPtr_08E78F99
gDataPtr_08E78F99:
    .incbin "baserom.gba", 0xE78F99, 0xE3
    .global gDataPtr_08E7907C
gDataPtr_08E7907C:
    .incbin "baserom.gba", 0xE7907C, 0x2EA
    .global gDataPtr_08E79366
gDataPtr_08E79366:
    .incbin "baserom.gba", 0xE79366, 0x4
    .global gDataPtr_08E7936A
gDataPtr_08E7936A:
    .incbin "baserom.gba", 0xE7936A, 0x1AC
    .global gDataPtr_08E79516
gDataPtr_08E79516:
    .incbin "baserom.gba", 0xE79516, 0x90
    .global gDataPtr_08E795A6
gDataPtr_08E795A6:
    .incbin "baserom.gba", 0xE795A6, 0xF0
    .global gDataPtr_08E79696
gDataPtr_08E79696:
    .incbin "baserom.gba", 0xE79696, 0x2BE
    .global gDataPtr_08E79954
gDataPtr_08E79954:
    .incbin "baserom.gba", 0xE79954, 0x4
    .global gDataPtr_08E79958
gDataPtr_08E79958:
    .incbin "baserom.gba", 0xE79958, 0x175
    .global gDataPtr_08E79ACD
gDataPtr_08E79ACD:
    .incbin "baserom.gba", 0xE79ACD, 0x16D
    .global gDataPtr_08E79C3A
gDataPtr_08E79C3A:
    .incbin "baserom.gba", 0xE79C3A, 0xF4
    .global gDataPtr_08E79D2E
gDataPtr_08E79D2E:
    .incbin "baserom.gba", 0xE79D2E, 0x1B7
    .global gDataPtr_08E79EE5
gDataPtr_08E79EE5:
    .incbin "baserom.gba", 0xE79EE5, 0x202
    .global gDataPtr_08E7A0E7
gDataPtr_08E7A0E7:
    .incbin "baserom.gba", 0xE7A0E7, 0x11A
    .global gDataPtr_08E7A201
gDataPtr_08E7A201:
    .incbin "baserom.gba", 0xE7A201, 0x127
    .global gDataPtr_08E7A328
gDataPtr_08E7A328:
    .incbin "baserom.gba", 0xE7A328, 0x130
    .global gDataPtr_08E7A458
gDataPtr_08E7A458:
    .4byte gDataPtr_08E775E8
    .4byte gDataPtr_08E7A464
    .4byte gDataPtr_08E7A470
    .global gDataPtr_08E7A464
gDataPtr_08E7A464:
    .4byte gDataPtr_08E7785D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7A470
gDataPtr_08E7A470:
    .4byte gDataPtr_08E77B08
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7A47C
gDataPtr_08E7A47C:
    .4byte gDataPtr_08E77DA8
    .4byte gDataPtr_08E7A494
    .4byte gDataPtr_08E7A4B8
    .global gDataPtr_08E7A488
gDataPtr_08E7A488:
    .4byte gDataPtr_08E77DAC
    .4byte gDataPtr_08E7A4A0
    .4byte gDataPtr_08E7A4B8
    .global gDataPtr_08E7A494
gDataPtr_08E7A494:
    .4byte gDataPtr_08E77DB0
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7A4A0
gDataPtr_08E7A4A0:
    .4byte gDataPtr_08E77F32
    .4byte gDataPtr_08E7A4AC
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E7A4AC
gDataPtr_08E7A4AC:
    .4byte gDataPtr_08E78048
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7A4B8
gDataPtr_08E7A4B8:
    .4byte gDataPtr_08E781B7
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7A4C4
gDataPtr_08E7A4C4:
    .4byte gDataPtr_08E782C7
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7A4D0
gDataPtr_08E7A4D0:
    .4byte gDataPtr_08E783BD
    .4byte gDataPtr_08E7A4DC
    .4byte gDataPtr_08E7A4F4
    .global gDataPtr_08E7A4DC
gDataPtr_08E7A4DC:
    .4byte gDataPtr_08E783C1
    .4byte gDataPtr_08E7A4E8
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E7A4E8
gDataPtr_08E7A4E8:
    .4byte gDataPtr_08E785E8
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7A4F4
gDataPtr_08E7A4F4:
    .4byte gDataPtr_08E786FD
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7A500
gDataPtr_08E7A500:
    .4byte gDataPtr_08E787CD
    .4byte gDataPtr_08E7A518
    .4byte gDataPtr_08E7A530
    .global gDataPtr_08E7A50C
gDataPtr_08E7A50C:
    .4byte gDataPtr_08E787D1
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7A518
gDataPtr_08E7A518:
    .4byte gDataPtr_08E78959
    .4byte gDataPtr_08E7A524
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E7A524
gDataPtr_08E7A524:
    .4byte gDataPtr_08E78A7C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7A530
gDataPtr_08E7A530:
    .4byte gDataPtr_08E78B87
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7A53C
gDataPtr_08E7A53C:
    .4byte gDataPtr_08E78C16
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7A548
gDataPtr_08E7A548:
    .4byte gDataPtr_08E78E3A
    .4byte gDataPtr_08E7A554
    .4byte gDataPtr_08E7A56C
    .global gDataPtr_08E7A554
gDataPtr_08E7A554:
    .4byte gDataPtr_08E78E3E
    .4byte gDataPtr_08E7A560
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E7A560
gDataPtr_08E7A560:
    .4byte gDataPtr_08E78EA0
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7A56C
gDataPtr_08E7A56C:
    .4byte gDataPtr_08E78F99
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7A578
gDataPtr_08E7A578:
    .4byte gDataPtr_08E7907C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7A584
gDataPtr_08E7A584:
    .4byte gDataPtr_08E79366
    .4byte gDataPtr_08E7A590
    .4byte gDataPtr_08E7A5A8
    .global gDataPtr_08E7A590
gDataPtr_08E7A590:
    .4byte gDataPtr_08E7936A
    .4byte gDataPtr_08E7A59C
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E7A59C
gDataPtr_08E7A59C:
    .4byte gDataPtr_08E79516
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7A5A8
gDataPtr_08E7A5A8:
    .4byte gDataPtr_08E795A6
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7A5B4
gDataPtr_08E7A5B4:
    .4byte gDataPtr_08E79696
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7A5C0
gDataPtr_08E7A5C0:
    .4byte gDataPtr_08E79954
    .4byte gDataPtr_08E7A5CC
    .4byte gDataPtr_08E7A5E4
    .global gDataPtr_08E7A5CC
gDataPtr_08E7A5CC:
    .4byte gDataPtr_08E79958
    .4byte gDataPtr_08E7A5D8
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E7A5D8
gDataPtr_08E7A5D8:
    .4byte gDataPtr_08E79ACD
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7A5E4
gDataPtr_08E7A5E4:
    .4byte gDataPtr_08E79C3A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7A5F0
gDataPtr_08E7A5F0:
    .4byte gDataPtr_08E79D2E
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7A5FC
gDataPtr_08E7A5FC:
    .4byte gDataPtr_08E79EE5
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7A608
gDataPtr_08E7A608:
    .4byte gDataPtr_08E7A0E7
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7A614
gDataPtr_08E7A614:
    .4byte gDataPtr_08E7A201
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7A620
gDataPtr_08E7A620:
    .4byte gDataPtr_08E7A328
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7A62C
gDataPtr_08E7A62C:
    .incbin "baserom.gba", 0xE7A62C, 0x4
    .global gDataPtr_08E7A630
gDataPtr_08E7A630:
    .incbin "baserom.gba", 0xE7A630, 0x4
    .global gDataPtr_08E7A634
gDataPtr_08E7A634:
    .incbin "baserom.gba", 0xE7A634, 0x1B1
    .global gDataPtr_08E7A7E5
gDataPtr_08E7A7E5:
    .incbin "baserom.gba", 0xE7A7E5, 0x1BD
    .global gDataPtr_08E7A9A2
gDataPtr_08E7A9A2:
    .incbin "baserom.gba", 0xE7A9A2, 0x10D
    .global gDataPtr_08E7AAAF
gDataPtr_08E7AAAF:
    .incbin "baserom.gba", 0xE7AAAF, 0x4
    .global gDataPtr_08E7AAB3
gDataPtr_08E7AAB3:
    .incbin "baserom.gba", 0xE7AAB3, 0x4
    .global gDataPtr_08E7AAB7
gDataPtr_08E7AAB7:
    .incbin "baserom.gba", 0xE7AAB7, 0x12D
    .global gDataPtr_08E7ABE4
gDataPtr_08E7ABE4:
    .incbin "baserom.gba", 0xE7ABE4, 0xDC
    .global gDataPtr_08E7ACC0
gDataPtr_08E7ACC0:
    .incbin "baserom.gba", 0xE7ACC0, 0xDA
    .global gDataPtr_08E7AD9A
gDataPtr_08E7AD9A:
    .incbin "baserom.gba", 0xE7AD9A, 0x13
    .global gDataPtr_08E7ADAD
gDataPtr_08E7ADAD:
    .incbin "baserom.gba", 0xE7ADAD, 0x4
    .global gDataPtr_08E7ADB1
gDataPtr_08E7ADB1:
    .incbin "baserom.gba", 0xE7ADB1, 0x4
    .global gDataPtr_08E7ADB5
gDataPtr_08E7ADB5:
    .incbin "baserom.gba", 0xE7ADB5, 0x4
    .global gDataPtr_08E7ADB9
gDataPtr_08E7ADB9:
    .incbin "baserom.gba", 0xE7ADB9, 0x120
    .global gDataPtr_08E7AED9
gDataPtr_08E7AED9:
    .incbin "baserom.gba", 0xE7AED9, 0x102
    .global gDataPtr_08E7AFDB
gDataPtr_08E7AFDB:
    .incbin "baserom.gba", 0xE7AFDB, 0xE0
    .global gDataPtr_08E7B0BB
gDataPtr_08E7B0BB:
    .incbin "baserom.gba", 0xE7B0BB, 0x4
    .global gDataPtr_08E7B0BF
gDataPtr_08E7B0BF:
    .incbin "baserom.gba", 0xE7B0BF, 0x4
    .global gDataPtr_08E7B0C3
gDataPtr_08E7B0C3:
    .incbin "baserom.gba", 0xE7B0C3, 0x190
    .global gDataPtr_08E7B253
gDataPtr_08E7B253:
    .incbin "baserom.gba", 0xE7B253, 0x114
    .global gDataPtr_08E7B367
gDataPtr_08E7B367:
    .incbin "baserom.gba", 0xE7B367, 0x9E
    .global gDataPtr_08E7B405
gDataPtr_08E7B405:
    .incbin "baserom.gba", 0xE7B405, 0x13
    .global gDataPtr_08E7B418
gDataPtr_08E7B418:
    .incbin "baserom.gba", 0xE7B418, 0xF8
    .global gDataPtr_08E7B510
gDataPtr_08E7B510:
    .incbin "baserom.gba", 0xE7B510, 0x4
    .global gDataPtr_08E7B514
gDataPtr_08E7B514:
    .incbin "baserom.gba", 0xE7B514, 0x4
    .global gDataPtr_08E7B518
gDataPtr_08E7B518:
    .incbin "baserom.gba", 0xE7B518, 0x158
    .global gDataPtr_08E7B670
gDataPtr_08E7B670:
    .incbin "baserom.gba", 0xE7B670, 0x5B
    .global gDataPtr_08E7B6CB
gDataPtr_08E7B6CB:
    .incbin "baserom.gba", 0xE7B6CB, 0x12B
    .global gDataPtr_08E7B7F6
gDataPtr_08E7B7F6:
    .incbin "baserom.gba", 0xE7B7F6, 0x4
    .global gDataPtr_08E7B7FA
gDataPtr_08E7B7FA:
    .incbin "baserom.gba", 0xE7B7FA, 0x4
    .global gDataPtr_08E7B7FE
gDataPtr_08E7B7FE:
    .incbin "baserom.gba", 0xE7B7FE, 0xD6
    .global gDataPtr_08E7B8D4
gDataPtr_08E7B8D4:
    .incbin "baserom.gba", 0xE7B8D4, 0x1D9
    .global gDataPtr_08E7BAAD
gDataPtr_08E7BAAD:
    .incbin "baserom.gba", 0xE7BAAD, 0x194
    .global gDataPtr_08E7BC41
gDataPtr_08E7BC41:
    .incbin "baserom.gba", 0xE7BC41, 0x13
    .global gDataPtr_08E7BC54
gDataPtr_08E7BC54:
    .incbin "baserom.gba", 0xE7BC54, 0x17C
    .global gDataPtr_08E7BDD0
gDataPtr_08E7BDD0:
    .incbin "baserom.gba", 0xE7BDD0, 0x4
    .global gDataPtr_08E7BDD4
gDataPtr_08E7BDD4:
    .incbin "baserom.gba", 0xE7BDD4, 0x4
    .global gDataPtr_08E7BDD8
gDataPtr_08E7BDD8:
    .incbin "baserom.gba", 0xE7BDD8, 0x4
    .global gDataPtr_08E7BDDC
gDataPtr_08E7BDDC:
    .incbin "baserom.gba", 0xE7BDDC, 0x428
    .global gDataPtr_08E7C204
gDataPtr_08E7C204:
    .incbin "baserom.gba", 0xE7C204, 0x4
    .global gDataPtr_08E7C208
gDataPtr_08E7C208:
    .incbin "baserom.gba", 0xE7C208, 0x298
    .global gDataPtr_08E7C4A0
gDataPtr_08E7C4A0:
    .incbin "baserom.gba", 0xE7C4A0, 0x126
    .global gDataPtr_08E7C5C6
gDataPtr_08E7C5C6:
    .incbin "baserom.gba", 0xE7C5C6, 0xC1
    .global gDataPtr_08E7C687
gDataPtr_08E7C687:
    .incbin "baserom.gba", 0xE7C687, 0x4
    .global gDataPtr_08E7C68B
gDataPtr_08E7C68B:
    .incbin "baserom.gba", 0xE7C68B, 0x4
    .global gDataPtr_08E7C68F
gDataPtr_08E7C68F:
    .incbin "baserom.gba", 0xE7C68F, 0xC1
    .global gDataPtr_08E7C750
gDataPtr_08E7C750:
    .incbin "baserom.gba", 0xE7C750, 0x240
    .global gDataPtr_08E7C990
gDataPtr_08E7C990:
    .incbin "baserom.gba", 0xE7C990, 0x2C4
    .global gDataPtr_08E7CC54
gDataPtr_08E7CC54:
    .incbin "baserom.gba", 0xE7CC54, 0x4
    .global gDataPtr_08E7CC58
gDataPtr_08E7CC58:
    .incbin "baserom.gba", 0xE7CC58, 0x4
    .global gDataPtr_08E7CC5C
gDataPtr_08E7CC5C:
    .incbin "baserom.gba", 0xE7CC5C, 0x4
    .global gDataPtr_08E7CC60
gDataPtr_08E7CC60:
    .incbin "baserom.gba", 0xE7CC60, 0xA
    .global gDataPtr_08E7CC6A
gDataPtr_08E7CC6A:
    .incbin "baserom.gba", 0xE7CC6A, 0xA
    .global gDataPtr_08E7CC74
gDataPtr_08E7CC74:
    .incbin "baserom.gba", 0xE7CC74, 0xA
    .global gDataPtr_08E7CC7E
gDataPtr_08E7CC7E:
    .incbin "baserom.gba", 0xE7CC7E, 0xA
    .global gDataPtr_08E7CC88
gDataPtr_08E7CC88:
    .incbin "baserom.gba", 0xE7CC88, 0x4
    .global gDataPtr_08E7CC8C
gDataPtr_08E7CC8C:
    .incbin "baserom.gba", 0xE7CC8C, 0x4
    .global gDataPtr_08E7CC90
gDataPtr_08E7CC90:
    .incbin "baserom.gba", 0xE7CC90, 0xC1
    .global gDataPtr_08E7CD51
gDataPtr_08E7CD51:
    .incbin "baserom.gba", 0xE7CD51, 0x16C
    .global gDataPtr_08E7CEBD
gDataPtr_08E7CEBD:
    .incbin "baserom.gba", 0xE7CEBD, 0x171
    .global gDataPtr_08E7D02E
gDataPtr_08E7D02E:
    .incbin "baserom.gba", 0xE7D02E, 0x4
    .global gDataPtr_08E7D032
gDataPtr_08E7D032:
    .incbin "baserom.gba", 0xE7D032, 0x4
    .global gDataPtr_08E7D036
gDataPtr_08E7D036:
    .incbin "baserom.gba", 0xE7D036, 0x12B
    .global gDataPtr_08E7D161
gDataPtr_08E7D161:
    .incbin "baserom.gba", 0xE7D161, 0x562
    .global gDataPtr_08E7D6C3
gDataPtr_08E7D6C3:
    .incbin "baserom.gba", 0xE7D6C3, 0x2B
    .global gDataPtr_08E7D6EE
gDataPtr_08E7D6EE:
    .incbin "baserom.gba", 0xE7D6EE, 0x4
    .global gDataPtr_08E7D6F2
gDataPtr_08E7D6F2:
    .incbin "baserom.gba", 0xE7D6F2, 0x16E
    .global gDataPtr_08E7D860
gDataPtr_08E7D860:
    .incbin "baserom.gba", 0xE7D860, 0x194
    .global gDataPtr_08E7D9F4
gDataPtr_08E7D9F4:
    .incbin "baserom.gba", 0xE7D9F4, 0x2B8
    .global gDataPtr_08E7DCAC
gDataPtr_08E7DCAC:
    .incbin "baserom.gba", 0xE7DCAC, 0x4
    .global gDataPtr_08E7DCB0
gDataPtr_08E7DCB0:
    .incbin "baserom.gba", 0xE7DCB0, 0x4
    .global gDataPtr_08E7DCB4
gDataPtr_08E7DCB4:
    .incbin "baserom.gba", 0xE7DCB4, 0x4
    .global gDataPtr_08E7DCB8
gDataPtr_08E7DCB8:
    .incbin "baserom.gba", 0xE7DCB8, 0x4
    .global gDataPtr_08E7DCBC
gDataPtr_08E7DCBC:
    .incbin "baserom.gba", 0xE7DCBC, 0x7
    .global gDataPtr_08E7DCC3
gDataPtr_08E7DCC3:
    .incbin "baserom.gba", 0xE7DCC3, 0x7
    .global gDataPtr_08E7DCCA
gDataPtr_08E7DCCA:
    .incbin "baserom.gba", 0xE7DCCA, 0x7
    .global gDataPtr_08E7DCD1
gDataPtr_08E7DCD1:
    .incbin "baserom.gba", 0xE7DCD1, 0x7
    .global gDataPtr_08E7DCD8
gDataPtr_08E7DCD8:
    .4byte gDataPtr_08E7A62C
    .4byte gDataPtr_08E7DCF0
    .4byte gDataPtr_08E7DCE4
    .global gDataPtr_08E7DCE4
gDataPtr_08E7DCE4:
    .4byte gDataPtr_08E7A630
    .4byte gDataPtr_08E7DCFC
    .4byte gDataPtr_08E7DD08
    .global gDataPtr_08E7DCF0
gDataPtr_08E7DCF0:
    .4byte gDataPtr_08E7A634
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DCFC
gDataPtr_08E7DCFC:
    .4byte gDataPtr_08E7A7E5
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DD08
gDataPtr_08E7DD08:
    .4byte gDataPtr_08E7A9A2
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DD14
gDataPtr_08E7DD14:
    .4byte gDataPtr_08E7AAAF
    .4byte gDataPtr_08E7DD2C
    .4byte gDataPtr_08E7DD20
    .global gDataPtr_08E7DD20
gDataPtr_08E7DD20:
    .4byte gDataPtr_08E7AAB3
    .4byte gDataPtr_08E7DD44
    .4byte gDataPtr_08E7DD38
    .global gDataPtr_08E7DD2C
gDataPtr_08E7DD2C:
    .4byte gDataPtr_08E7AAB7
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DD38
gDataPtr_08E7DD38:
    .4byte gDataPtr_08E7ABE4
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DD44
gDataPtr_08E7DD44:
    .4byte gDataPtr_08E7ACC0
    .4byte gDataPtr_08E7DD5C
    .4byte gDataPtr_08E7DD50
    .global gDataPtr_08E7DD50
gDataPtr_08E7DD50:
    .4byte gDataPtr_08E7AD9A
    .4byte gDataPtr_08F0404C
    .4byte gNullScript
    .global gDataPtr_08E7DD5C
gDataPtr_08E7DD5C:
    .4byte gDataPtr_08E7ADAD
    .4byte gDataPtr_08E7DD08
    .4byte gNullScript
    .global gDataPtr_08E7DD68
gDataPtr_08E7DD68:
    .4byte gDataPtr_08E7ADB1
    .4byte gDataPtr_08E7DD80
    .4byte gDataPtr_08E7DD74
    .global gDataPtr_08E7DD74
gDataPtr_08E7DD74:
    .4byte gDataPtr_08E7ADB5
    .4byte gDataPtr_08E7DD8C
    .4byte gDataPtr_08E7DD98
    .global gDataPtr_08E7DD80
gDataPtr_08E7DD80:
    .4byte gDataPtr_08E7ADB9
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DD8C
gDataPtr_08E7DD8C:
    .4byte gDataPtr_08E7AED9
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DD98
gDataPtr_08E7DD98:
    .4byte gDataPtr_08E7AFDB
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DDA4
gDataPtr_08E7DDA4:
    .4byte gDataPtr_08E7B0BB
    .4byte gDataPtr_08E7DDBC
    .4byte gDataPtr_08E7DDB0
    .global gDataPtr_08E7DDB0
gDataPtr_08E7DDB0:
    .4byte gDataPtr_08E7B0BF
    .4byte gDataPtr_08E7DDD4
    .4byte gDataPtr_08E7DDC8
    .global gDataPtr_08E7DDBC
gDataPtr_08E7DDBC:
    .4byte gDataPtr_08E7B0C3
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DDC8
gDataPtr_08E7DDC8:
    .4byte gDataPtr_08E7B253
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DDD4
gDataPtr_08E7DDD4:
    .4byte gDataPtr_08E7B367
    .4byte gDataPtr_08E7DDEC
    .4byte gDataPtr_08E7DDE0
    .global gDataPtr_08E7DDE0
gDataPtr_08E7DDE0:
    .4byte gDataPtr_08E7B405
    .4byte gDataPtr_08F0404C
    .4byte gNullScript
    .global gDataPtr_08E7DDEC
gDataPtr_08E7DDEC:
    .4byte gDataPtr_08E7B418
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DDF8
gDataPtr_08E7DDF8:
    .4byte gDataPtr_08E7B510
    .4byte gDataPtr_08E7DE10
    .4byte gDataPtr_08E7DE04
    .global gDataPtr_08E7DE04
gDataPtr_08E7DE04:
    .4byte gDataPtr_08E7B514
    .4byte gDataPtr_08E7DE28
    .4byte gDataPtr_08E7DE1C
    .global gDataPtr_08E7DE10
gDataPtr_08E7DE10:
    .4byte gDataPtr_08E7B518
    .4byte gDataPtr_08E7DE88
    .4byte gNullScript
    .global gDataPtr_08E7DE1C
gDataPtr_08E7DE1C:
    .4byte gDataPtr_08E7B670
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DE28
gDataPtr_08E7DE28:
    .4byte gDataPtr_08E7B6CB
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DE34
gDataPtr_08E7DE34:
    .4byte gDataPtr_08E7B7F6
    .4byte gDataPtr_08E7DE10
    .4byte gDataPtr_08E7DE40
    .global gDataPtr_08E7DE40
gDataPtr_08E7DE40:
    .4byte gDataPtr_08E7B7FA
    .4byte gDataPtr_08E7DE58
    .4byte gDataPtr_08E7DE4C
    .global gDataPtr_08E7DE4C
gDataPtr_08E7DE4C:
    .4byte gDataPtr_08E7B7FE
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DE58
gDataPtr_08E7DE58:
    .4byte gDataPtr_08E7B8D4
    .4byte gDataPtr_08E7DE64
    .4byte gDataPtr_08E7DE70
    .global gDataPtr_08E7DE64
gDataPtr_08E7DE64:
    .4byte gDataPtr_08E7BAAD
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DE70
gDataPtr_08E7DE70:
    .4byte gDataPtr_08E7BC41
    .4byte gDataPtr_08F0404C
    .4byte gNullScript
    .global gDataPtr_08E7DE7C
gDataPtr_08E7DE7C:
    .4byte gDataPtr_08E7BC54
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DE88
gDataPtr_08E7DE88:
    .4byte gDataPtr_08E7BDD0
    .4byte gNullScript
    .4byte gDataPtr_08E7DE94
    .global gDataPtr_08E7DE94
gDataPtr_08E7DE94:
    .4byte gDataPtr_08E7BDD4
    .4byte gNullScript
    .4byte gDataPtr_08E7DEA0
    .global gDataPtr_08E7DEA0
gDataPtr_08E7DEA0:
    .4byte gDataPtr_08E7BDD8
    .4byte gNullScript
    .4byte gDataPtr_08E7DEAC
    .global gDataPtr_08E7DEAC
gDataPtr_08E7DEAC:
    .4byte gDataPtr_08E7BDDC
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DEB8
gDataPtr_08E7DEB8:
    .4byte gDataPtr_08E7C204
    .4byte gDataPtr_08E7DEC4
    .4byte gDataPtr_08E7DED0
    .global gDataPtr_08E7DEC4
gDataPtr_08E7DEC4:
    .4byte gDataPtr_08E7C208
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DED0
gDataPtr_08E7DED0:
    .4byte gDataPtr_08E7C4A0
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DEDC
gDataPtr_08E7DEDC:
    .4byte gDataPtr_08E7C5C6
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DEE8
gDataPtr_08E7DEE8:
    .4byte gDataPtr_08E7C687
    .4byte gDataPtr_08E7DEF4
    .4byte gDataPtr_08E7DF18
    .global gDataPtr_08E7DEF4
gDataPtr_08E7DEF4:
    .4byte gDataPtr_08E7C68B
    .4byte gDataPtr_08E7DF00
    .4byte gDataPtr_08E7DF0C
    .global gDataPtr_08E7DF00
gDataPtr_08E7DF00:
    .4byte gDataPtr_08E7C68F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DF0C
gDataPtr_08E7DF0C:
    .4byte gDataPtr_08E7C750
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DF18
gDataPtr_08E7DF18:
    .4byte gDataPtr_08E7C990
    .4byte gDataPtr_08E7DF24
    .4byte gNullScript
    .global gDataPtr_08E7DF24
gDataPtr_08E7DF24:
    .4byte gDataPtr_08E7CC54
    .4byte gDataPtr_08E7DF48
    .4byte gDataPtr_08E7DF30
    .global gDataPtr_08E7DF30
gDataPtr_08E7DF30:
    .4byte gDataPtr_08E7CC58
    .4byte gDataPtr_08E7DF54
    .4byte gDataPtr_08E7DF3C
    .global gDataPtr_08E7DF3C
gDataPtr_08E7DF3C:
    .4byte gDataPtr_08E7CC5C
    .4byte gDataPtr_08E7DF60
    .4byte gDataPtr_08E7DF6C
    .global gDataPtr_08E7DF48
gDataPtr_08E7DF48:
    .4byte gDataPtr_08E7CC60
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DF54
gDataPtr_08E7DF54:
    .4byte gDataPtr_08E7CC6A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DF60
gDataPtr_08E7DF60:
    .4byte gDataPtr_08E7CC74
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DF6C
gDataPtr_08E7DF6C:
    .4byte gDataPtr_08E7CC7E
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DF78
gDataPtr_08E7DF78:
    .4byte gDataPtr_08E7CC88
    .4byte gDataPtr_08E7DF84
    .4byte gDataPtr_08E7DFA8
    .global gDataPtr_08E7DF84
gDataPtr_08E7DF84:
    .4byte gDataPtr_08E7CC8C
    .4byte gDataPtr_08E7DF90
    .4byte gDataPtr_08E7DF9C
    .global gDataPtr_08E7DF90
gDataPtr_08E7DF90:
    .4byte gDataPtr_08E7CC90
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DF9C
gDataPtr_08E7DF9C:
    .4byte gDataPtr_08E7CD51
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DFA8
gDataPtr_08E7DFA8:
    .4byte gDataPtr_08E7CEBD
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DFB4
gDataPtr_08E7DFB4:
    .4byte gDataPtr_08E7D02E
    .4byte gDataPtr_08E7DFCC
    .4byte gDataPtr_08E7DFE4
    .global gDataPtr_08E7DFC0
gDataPtr_08E7DFC0:
    .4byte gDataPtr_08E7D032
    .4byte gDataPtr_08E7DFCC
    .4byte gDataPtr_08E7DFE4
    .global gDataPtr_08E7DFCC
gDataPtr_08E7DFCC:
    .4byte gDataPtr_08E7D036
    .4byte gDataPtr_08E7DFD8
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E7DFD8
gDataPtr_08E7DFD8:
    .4byte gDataPtr_08E7D161
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DFE4
gDataPtr_08E7DFE4:
    .4byte gDataPtr_08E7D6C3
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7DFF0
gDataPtr_08E7DFF0:
    .4byte gDataPtr_08E7D6EE
    .4byte gDataPtr_08E7DFFC
    .4byte gDataPtr_08E7E008
    .global gDataPtr_08E7DFFC
gDataPtr_08E7DFFC:
    .4byte gDataPtr_08E7D6F2
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7E008
gDataPtr_08E7E008:
    .4byte gDataPtr_08E7D860
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7E014
gDataPtr_08E7E014:
    .4byte gDataPtr_08E7D9F4
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7E020
gDataPtr_08E7E020:
    .incbin "baserom.gba", 0xE7E020, 0xC
    .global gDataPtr_08E7E02C
gDataPtr_08E7E02C:
    .4byte gDataPtr_08E7DCAC
    .4byte gDataPtr_08E7E038
    .4byte gDataPtr_08F04244
    .global gDataPtr_08E7E038
gDataPtr_08E7E038:
    .4byte gDataPtr_08E7DCB0
    .4byte gDataPtr_08E7E05C
    .4byte gDataPtr_08E7E044
    .global gDataPtr_08E7E044
gDataPtr_08E7E044:
    .4byte gDataPtr_08E7DCB4
    .4byte gDataPtr_08E7E068
    .4byte gDataPtr_08E7E050
    .global gDataPtr_08E7E050
gDataPtr_08E7E050:
    .4byte gDataPtr_08E7DCB8
    .4byte gDataPtr_08E7E074
    .4byte gDataPtr_08E7E080
    .global gDataPtr_08E7E05C
gDataPtr_08E7E05C:
    .4byte gDataPtr_08E7DCBC
    .4byte gDataPtr_08F04244
    .4byte gNullScript
    .global gDataPtr_08E7E068
gDataPtr_08E7E068:
    .4byte gDataPtr_08E7DCC3
    .4byte gDataPtr_08F04244
    .4byte gNullScript
    .global gDataPtr_08E7E074
gDataPtr_08E7E074:
    .4byte gDataPtr_08E7DCCA
    .4byte gDataPtr_08F04244
    .4byte gNullScript
    .global gDataPtr_08E7E080
gDataPtr_08E7E080:
    .4byte gDataPtr_08E7DCD1
    .4byte gDataPtr_08F04244
    .4byte gNullScript
    .global gDataPtr_08E7E08C
gDataPtr_08E7E08C:
    .incbin "baserom.gba", 0xE7E08C, 0x17
    .global gDataPtr_08E7E0A3
gDataPtr_08E7E0A3:
    .incbin "baserom.gba", 0xE7E0A3, 0x2A3
    .global gDataPtr_08E7E346
gDataPtr_08E7E346:
    .incbin "baserom.gba", 0xE7E346, 0x237
    .global gDataPtr_08E7E57D
gDataPtr_08E7E57D:
    .incbin "baserom.gba", 0xE7E57D, 0x13
    .global gDataPtr_08E7E590
gDataPtr_08E7E590:
    .incbin "baserom.gba", 0xE7E590, 0x3A5
    .global gDataPtr_08E7E935
gDataPtr_08E7E935:
    .incbin "baserom.gba", 0xE7E935, 0xE3
    .global gDataPtr_08E7EA18
gDataPtr_08E7EA18:
    .incbin "baserom.gba", 0xE7EA18, 0x166
    .global gDataPtr_08E7EB7E
gDataPtr_08E7EB7E:
    .incbin "baserom.gba", 0xE7EB7E, 0x4
    .global gDataPtr_08E7EB82
gDataPtr_08E7EB82:
    .incbin "baserom.gba", 0xE7EB82, 0x4
    .global gDataPtr_08E7EB86
gDataPtr_08E7EB86:
    .incbin "baserom.gba", 0xE7EB86, 0x122
    .global gDataPtr_08E7ECA8
gDataPtr_08E7ECA8:
    .incbin "baserom.gba", 0xE7ECA8, 0xAF
    .global gDataPtr_08E7ED57
gDataPtr_08E7ED57:
    .incbin "baserom.gba", 0xE7ED57, 0x7
    .global gDataPtr_08E7ED5E
gDataPtr_08E7ED5E:
    .incbin "baserom.gba", 0xE7ED5E, 0x2B
    .global gDataPtr_08E7ED89
gDataPtr_08E7ED89:
    .incbin "baserom.gba", 0xE7ED89, 0x1DA
    .global gDataPtr_08E7EF63
gDataPtr_08E7EF63:
    .incbin "baserom.gba", 0xE7EF63, 0x1A9
    .global gDataPtr_08E7F10C
gDataPtr_08E7F10C:
    .4byte gDataPtr_08E7E08C
    .4byte gDataPtr_08E7F118
    .4byte gNullScript
    .global gDataPtr_08E7F118
gDataPtr_08E7F118:
    .4byte gDataPtr_08E7E0A3
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7F124
gDataPtr_08E7F124:
    .4byte gDataPtr_08E7E346
    .4byte gDataPtr_08E7F13C
    .4byte gDataPtr_08E7F130
    .global gDataPtr_08E7F130
gDataPtr_08E7F130:
    .4byte gDataPtr_08E7E57D
    .4byte gDataPtr_08F0404C
    .4byte gNullScript
    .global gDataPtr_08E7F13C
gDataPtr_08E7F13C:
    .4byte gDataPtr_08E7E590
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7F148
gDataPtr_08E7F148:
    .4byte gDataPtr_08E7E935
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7F154
gDataPtr_08E7F154:
    .4byte gDataPtr_08E7EA18
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7F160
gDataPtr_08E7F160:
    .4byte gDataPtr_08E7EB7E
    .4byte gDataPtr_08E7F178
    .4byte gDataPtr_08E7F19C
    .global gDataPtr_08E7F16C
gDataPtr_08E7F16C:
    .4byte gDataPtr_08E7EB82
    .4byte gDataPtr_08E7F178
    .4byte gDataPtr_08E7F19C
    .global gDataPtr_08E7F178
gDataPtr_08E7F178:
    .4byte gDataPtr_08E7EB86
    .4byte gDataPtr_08E7F184
    .4byte gDataPtr_08E7F190
    .global gDataPtr_08E7F184
gDataPtr_08E7F184:
    .4byte gDataPtr_08E7ECA8
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7F190
gDataPtr_08E7F190:
    .4byte gDataPtr_08E7ED57
    .4byte gDataPtr_08F0404C
    .4byte gNullScript
    .global gDataPtr_08E7F19C
gDataPtr_08E7F19C:
    .4byte gDataPtr_08E7ED5E
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7F1A8
gDataPtr_08E7F1A8:
    .4byte gDataPtr_08E7ED89
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7F1B4
gDataPtr_08E7F1B4:
    .4byte gDataPtr_08E7EF63
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E7F1C0
gDataPtr_08E7F1C0:
    .incbin "baserom.gba", 0xE7F1C0, 0x4
    .global gDataPtr_08E7F1C4
gDataPtr_08E7F1C4:
    .incbin "baserom.gba", 0xE7F1C4, 0x4
    .global gDataPtr_08E7F1C8
gDataPtr_08E7F1C8:
    .incbin "baserom.gba", 0xE7F1C8, 0x125
    .global gDataPtr_08E7F2ED
gDataPtr_08E7F2ED:
    .incbin "baserom.gba", 0xE7F2ED, 0x54
    .global gDataPtr_08E7F341
gDataPtr_08E7F341:
    .incbin "baserom.gba", 0xE7F341, 0x1C
    .global gDataPtr_08E7F35D
gDataPtr_08E7F35D:
    .incbin "baserom.gba", 0xE7F35D, 0x13A
    .global gDataPtr_08E7F497
gDataPtr_08E7F497:
    .incbin "baserom.gba", 0xE7F497, 0x15B
    .global gDataPtr_08E7F5F2
gDataPtr_08E7F5F2:
    .incbin "baserom.gba", 0xE7F5F2, 0x4
    .global gDataPtr_08E7F5F6
gDataPtr_08E7F5F6:
    .incbin "baserom.gba", 0xE7F5F6, 0x4
    .global gDataPtr_08E7F5FA
gDataPtr_08E7F5FA:
    .incbin "baserom.gba", 0xE7F5FA, 0x2A4
    .global gDataPtr_08E7F89E
gDataPtr_08E7F89E:
    .incbin "baserom.gba", 0xE7F89E, 0x1C
    .global gDataPtr_08E7F8BA
gDataPtr_08E7F8BA:
    .incbin "baserom.gba", 0xE7F8BA, 0x1C1
    .global gDataPtr_08E7FA7B
gDataPtr_08E7FA7B:
    .incbin "baserom.gba", 0xE7FA7B, 0xFE
    .global gDataPtr_08E7FB79
gDataPtr_08E7FB79:
    .incbin "baserom.gba", 0xE7FB79, 0x11B
    .global gDataPtr_08E7FC94
gDataPtr_08E7FC94:
    .incbin "baserom.gba", 0xE7FC94, 0x2E7
    .global gDataPtr_08E7FF7B
gDataPtr_08E7FF7B:
    .incbin "baserom.gba", 0xE7FF7B, 0xA7
    .global gDataPtr_08E80022
gDataPtr_08E80022:
    .incbin "baserom.gba", 0xE80022, 0x137
    .global gDataPtr_08E80159
gDataPtr_08E80159:
    .incbin "baserom.gba", 0xE80159, 0x4
    .global gDataPtr_08E8015D
gDataPtr_08E8015D:
    .incbin "baserom.gba", 0xE8015D, 0x102
    .global gDataPtr_08E8025F
gDataPtr_08E8025F:
    .incbin "baserom.gba", 0xE8025F, 0x4
    .global gDataPtr_08E80263
gDataPtr_08E80263:
    .incbin "baserom.gba", 0xE80263, 0x5
    .global gDataPtr_08E80268
gDataPtr_08E80268:
    .incbin "baserom.gba", 0xE80268, 0x5
    .global gDataPtr_08E8026D
gDataPtr_08E8026D:
    .incbin "baserom.gba", 0xE8026D, 0x104
    .global gDataPtr_08E80371
gDataPtr_08E80371:
    .incbin "baserom.gba", 0xE80371, 0x1FF
    .global gDataPtr_08E80570
gDataPtr_08E80570:
    .incbin "baserom.gba", 0xE80570, 0x1DA
    .global gDataPtr_08E8074A
gDataPtr_08E8074A:
    .incbin "baserom.gba", 0xE8074A, 0xA
    .global gDataPtr_08E80754
gDataPtr_08E80754:
    .incbin "baserom.gba", 0xE80754, 0x1E1
    .global gDataPtr_08E80935
gDataPtr_08E80935:
    .incbin "baserom.gba", 0xE80935, 0xE3
    .global gDataPtr_08E80A18
gDataPtr_08E80A18:
    .4byte gDataPtr_08E7F1C0
    .4byte gDataPtr_08E80A30
    .4byte gDataPtr_08E80A54
    .global gDataPtr_08E80A24
gDataPtr_08E80A24:
    .4byte gDataPtr_08E7F1C4
    .4byte gDataPtr_08E80A3C
    .4byte gDataPtr_08E80A60
    .global gDataPtr_08E80A30
gDataPtr_08E80A30:
    .4byte gDataPtr_08E7F1C8
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E80A3C
gDataPtr_08E80A3C:
    .4byte gDataPtr_08E7F2ED
    .4byte gDataPtr_08E80A54
    .4byte gDataPtr_08E80A48
    .global gDataPtr_08E80A48
gDataPtr_08E80A48:
    .4byte gDataPtr_08E7F341
    .4byte gDataPtr_08F0404C
    .4byte gNullScript
    .global gDataPtr_08E80A54
gDataPtr_08E80A54:
    .4byte gDataPtr_08E7F35D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E80A60
gDataPtr_08E80A60:
    .4byte gDataPtr_08E7F497
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E80A6C
gDataPtr_08E80A6C:
    .4byte gDataPtr_08E7F5F2
    .4byte gDataPtr_08E80A84
    .4byte gDataPtr_08E80AA8
    .global gDataPtr_08E80A78
gDataPtr_08E80A78:
    .4byte gDataPtr_08E7F5F6
    .4byte gDataPtr_08E80A84
    .4byte gDataPtr_08E80AB4
    .global gDataPtr_08E80A84
gDataPtr_08E80A84:
    .4byte gDataPtr_08E7F5FA
    .4byte gDataPtr_08E80A9C
    .4byte gDataPtr_08E80A90
    .global gDataPtr_08E80A90
gDataPtr_08E80A90:
    .4byte gDataPtr_08E7F89E
    .4byte gDataPtr_08F0404C
    .4byte gNullScript
    .global gDataPtr_08E80A9C
gDataPtr_08E80A9C:
    .4byte gDataPtr_08E7F8BA
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E80AA8
gDataPtr_08E80AA8:
    .4byte gDataPtr_08E7FA7B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E80AB4
gDataPtr_08E80AB4:
    .4byte gDataPtr_08E7FB79
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E80AC0
gDataPtr_08E80AC0:
    .4byte gDataPtr_08E7FC94
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E80ACC
gDataPtr_08E80ACC:
    .4byte gDataPtr_08E7FF7B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E80AD8
gDataPtr_08E80AD8:
    .4byte gDataPtr_08E80022
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E80AE4
gDataPtr_08E80AE4:
    .4byte gDataPtr_08E80159
    .4byte gDataPtr_08E80AF0
    .4byte gDataPtr_08E80B20
    .global gDataPtr_08E80AF0
gDataPtr_08E80AF0:
    .4byte gDataPtr_08E8015D
    .4byte gDataPtr_08E80AFC
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E80AFC
gDataPtr_08E80AFC:
    .4byte gDataPtr_08E8025F
    .4byte gDataPtr_08E80B08
    .4byte gDataPtr_08E80B14
    .global gDataPtr_08E80B08
gDataPtr_08E80B08:
    .4byte gDataPtr_08E80263
    .4byte gDataPtr_08E80B20
    .4byte gNullScript
    .global gDataPtr_08E80B14
gDataPtr_08E80B14:
    .4byte gDataPtr_08E80268
    .4byte gDataPtr_08E80B20
    .4byte gNullScript
    .global gDataPtr_08E80B20
gDataPtr_08E80B20:
    .4byte gDataPtr_08E8026D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E80B2C
gDataPtr_08E80B2C:
    .4byte gDataPtr_08E80371
    .4byte gDataPtr_08E80B38
    .4byte gDataPtr_08E80B44
    .global gDataPtr_08E80B38
gDataPtr_08E80B38:
    .4byte gDataPtr_08E80570
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E80B44
gDataPtr_08E80B44:
    .4byte gDataPtr_08E8074A
    .4byte gDataPtr_08F0404C
    .4byte gNullScript
    .global gDataPtr_08E80B50
gDataPtr_08E80B50:
    .4byte gDataPtr_08E80754
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E80B5C
gDataPtr_08E80B5C:
    .4byte gDataPtr_08E80935
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E80B68
gDataPtr_08E80B68:
    .incbin "baserom.gba", 0xE80B68, 0x41
    .global gDataPtr_08E80BA9
gDataPtr_08E80BA9:
    .incbin "baserom.gba", 0xE80BA9, 0x4
    .global gDataPtr_08E80BAD
gDataPtr_08E80BAD:
    .incbin "baserom.gba", 0xE80BAD, 0x4
    .global gDataPtr_08E80BB1
gDataPtr_08E80BB1:
    .incbin "baserom.gba", 0xE80BB1, 0x3B2
    .global gDataPtr_08E80F63
gDataPtr_08E80F63:
    .incbin "baserom.gba", 0xE80F63, 0x352
    .global gDataPtr_08E812B5
gDataPtr_08E812B5:
    .incbin "baserom.gba", 0xE812B5, 0xC3
    .global gDataPtr_08E81378
gDataPtr_08E81378:
    .incbin "baserom.gba", 0xE81378, 0x3CB
    .global gDataPtr_08E81743
gDataPtr_08E81743:
    .incbin "baserom.gba", 0xE81743, 0x2D4
    .global gDataPtr_08E81A17
gDataPtr_08E81A17:
    .incbin "baserom.gba", 0xE81A17, 0x186
    .global gDataPtr_08E81B9D
gDataPtr_08E81B9D:
    .incbin "baserom.gba", 0xE81B9D, 0x22A
    .global gDataPtr_08E81DC7
gDataPtr_08E81DC7:
    .incbin "baserom.gba", 0xE81DC7, 0x55F
    .global gDataPtr_08E82326
gDataPtr_08E82326:
    .incbin "baserom.gba", 0xE82326, 0x1F6
    .global gDataPtr_08E8251C
gDataPtr_08E8251C:
    .incbin "baserom.gba", 0xE8251C, 0x105
    .global gDataPtr_08E82621
gDataPtr_08E82621:
    .incbin "baserom.gba", 0xE82621, 0x82E
    .global gDataPtr_08E82E4F
gDataPtr_08E82E4F:
    .incbin "baserom.gba", 0xE82E4F, 0x26B
    .global gDataPtr_08E830BA
gDataPtr_08E830BA:
    .incbin "baserom.gba", 0xE830BA, 0x33E
    .global gDataPtr_08E833F8
gDataPtr_08E833F8:
    .incbin "baserom.gba", 0xE833F8, 0x2B1
    .global gDataPtr_08E836A9
gDataPtr_08E836A9:
    .incbin "baserom.gba", 0xE836A9, 0x3CF
    .global gDataPtr_08E83A78
gDataPtr_08E83A78:
    .4byte gDataPtr_08E80B68
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E83A84
gDataPtr_08E83A84:
    .4byte gDataPtr_08E80BA9
    .4byte gDataPtr_08E83A9C
    .4byte gDataPtr_08E83B44
    .global gDataPtr_08E83A90
gDataPtr_08E83A90:
    .4byte gDataPtr_08E80BAD
    .4byte gDataPtr_08E83A9C
    .4byte gDataPtr_08E83B44
    .global gDataPtr_08E83A9C
gDataPtr_08E83A9C:
    .4byte gDataPtr_08E80BB1
    .4byte gDataPtr_08E83AA8
    .4byte gDataPtr_08E83AB4
    .global gDataPtr_08E83AA8
gDataPtr_08E83AA8:
    .4byte gDataPtr_08E80F63
    .4byte gDataPtr_08E83AC0
    .4byte gNullScript
    .global gDataPtr_08E83AB4
gDataPtr_08E83AB4:
    .4byte gDataPtr_08E812B5
    .4byte gDataPtr_08E83AC0
    .4byte gNullScript
    .global gDataPtr_08E83AC0
gDataPtr_08E83AC0:
    .4byte gDataPtr_08E81378
    .4byte gDataPtr_08E83ACC
    .4byte gDataPtr_08E83AD8
    .global gDataPtr_08E83ACC
gDataPtr_08E83ACC:
    .4byte gDataPtr_08E81743
    .4byte gDataPtr_08E83AE4
    .4byte gNullScript
    .global gDataPtr_08E83AD8
gDataPtr_08E83AD8:
    .4byte gDataPtr_08E81A17
    .4byte gDataPtr_08E83AE4
    .4byte gNullScript
    .global gDataPtr_08E83AE4
gDataPtr_08E83AE4:
    .4byte gDataPtr_08E81B9D
    .4byte gDataPtr_08E83AF0
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E83AF0
gDataPtr_08E83AF0:
    .4byte gDataPtr_08E81DC7
    .4byte gDataPtr_08E83AFC
    .4byte gDataPtr_08E83B08
    .global gDataPtr_08E83AFC
gDataPtr_08E83AFC:
    .4byte gDataPtr_08E82326
    .4byte gDataPtr_08E83B14
    .4byte gNullScript
    .global gDataPtr_08E83B08
gDataPtr_08E83B08:
    .4byte gDataPtr_08E8251C
    .4byte gDataPtr_08E83B14
    .4byte gNullScript
    .global gDataPtr_08E83B14
gDataPtr_08E83B14:
    .4byte gDataPtr_08E82621
    .4byte gDataPtr_08E83B20
    .4byte gDataPtr_08E83B2C
    .global gDataPtr_08E83B20
gDataPtr_08E83B20:
    .4byte gDataPtr_08E82E4F
    .4byte gDataPtr_08E83B38
    .4byte gNullScript
    .global gDataPtr_08E83B2C
gDataPtr_08E83B2C:
    .4byte gDataPtr_08E830BA
    .4byte gDataPtr_08E83B38
    .4byte gNullScript
    .global gDataPtr_08E83B38
gDataPtr_08E83B38:
    .4byte gDataPtr_08E833F8
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E83B44
gDataPtr_08E83B44:
    .4byte gDataPtr_08E836A9
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E83B50
gDataPtr_08E83B50:
    .incbin "baserom.gba", 0xE83B50, 0xFB
    .global gDataPtr_08E83C4B
gDataPtr_08E83C4B:
    .incbin "baserom.gba", 0xE83C4B, 0x112
    .global gDataPtr_08E83D5D
gDataPtr_08E83D5D:
    .incbin "baserom.gba", 0xE83D5D, 0x237
    .global gDataPtr_08E83F94
gDataPtr_08E83F94:
    .incbin "baserom.gba", 0xE83F94, 0x4
    .global gDataPtr_08E83F98
gDataPtr_08E83F98:
    .incbin "baserom.gba", 0xE83F98, 0x161
    .global gDataPtr_08E840F9
gDataPtr_08E840F9:
    .incbin "baserom.gba", 0xE840F9, 0x139
    .global gDataPtr_08E84232
gDataPtr_08E84232:
    .incbin "baserom.gba", 0xE84232, 0x1AF
    .global gDataPtr_08E843E1
gDataPtr_08E843E1:
    .incbin "baserom.gba", 0xE843E1, 0x98
    .global gDataPtr_08E84479
gDataPtr_08E84479:
    .incbin "baserom.gba", 0xE84479, 0x65
    .global gDataPtr_08E844DE
gDataPtr_08E844DE:
    .incbin "baserom.gba", 0xE844DE, 0xD
    .global gDataPtr_08E844EB
gDataPtr_08E844EB:
    .incbin "baserom.gba", 0xE844EB, 0x130
    .global gDataPtr_08E8461B
gDataPtr_08E8461B:
    .incbin "baserom.gba", 0xE8461B, 0x15C
    .global gDataPtr_08E84777
gDataPtr_08E84777:
    .incbin "baserom.gba", 0xE84777, 0x3C0
    .global gDataPtr_08E84B37
gDataPtr_08E84B37:
    .incbin "baserom.gba", 0xE84B37, 0x4
    .global gDataPtr_08E84B3B
gDataPtr_08E84B3B:
    .incbin "baserom.gba", 0xE84B3B, 0x181
    .global gDataPtr_08E84CBC
gDataPtr_08E84CBC:
    .incbin "baserom.gba", 0xE84CBC, 0x147
    .global gDataPtr_08E84E03
gDataPtr_08E84E03:
    .incbin "baserom.gba", 0xE84E03, 0x12D
    .global gDataPtr_08E84F30
gDataPtr_08E84F30:
    .4byte gDataPtr_08E83B50
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E84F3C
gDataPtr_08E84F3C:
    .4byte gDataPtr_08E83C4B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E84F48
gDataPtr_08E84F48:
    .4byte gDataPtr_08E83D5D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E84F54
gDataPtr_08E84F54:
    .4byte gDataPtr_08E83F94
    .4byte gDataPtr_08E84F60
    .4byte gDataPtr_08E84F78
    .global gDataPtr_08E84F60
gDataPtr_08E84F60:
    .4byte gDataPtr_08E83F98
    .4byte gDataPtr_08E84F6C
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E84F6C
gDataPtr_08E84F6C:
    .4byte gDataPtr_08E840F9
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E84F78
gDataPtr_08E84F78:
    .4byte gDataPtr_08E84232
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E84F84
gDataPtr_08E84F84:
    .4byte gDataPtr_08E843E1
    .4byte gDataPtr_08E84F90
    .4byte gDataPtr_08E84F9C
    .global gDataPtr_08E84F90
gDataPtr_08E84F90:
    .4byte gDataPtr_08E84479
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E84F9C
gDataPtr_08E84F9C:
    .4byte gDataPtr_08E844DE
    .4byte gDataPtr_08F0404C
    .4byte gNullScript
    .global gDataPtr_08E84FA8
gDataPtr_08E84FA8:
    .4byte gDataPtr_08E844EB
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E84FB4
gDataPtr_08E84FB4:
    .4byte gDataPtr_08E8461B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E84FC0
gDataPtr_08E84FC0:
    .4byte gDataPtr_08E84777
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E84FCC
gDataPtr_08E84FCC:
    .4byte gDataPtr_08E84B37
    .4byte gDataPtr_08E84FD8
    .4byte gDataPtr_08E84FF0
    .global gDataPtr_08E84FD8
gDataPtr_08E84FD8:
    .4byte gDataPtr_08E84B3B
    .4byte gDataPtr_08E84FE4
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E84FE4
gDataPtr_08E84FE4:
    .4byte gDataPtr_08E84CBC
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E84FF0
gDataPtr_08E84FF0:
    .4byte gDataPtr_08E84E03
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E84FFC
gDataPtr_08E84FFC:
    .incbin "baserom.gba", 0xE84FFC, 0x101
    .global gDataPtr_08E850FD
gDataPtr_08E850FD:
    .incbin "baserom.gba", 0xE850FD, 0x4
    .global gDataPtr_08E85101
gDataPtr_08E85101:
    .incbin "baserom.gba", 0xE85101, 0x268
    .global gDataPtr_08E85369
gDataPtr_08E85369:
    .incbin "baserom.gba", 0xE85369, 0x120
    .global gDataPtr_08E85489
gDataPtr_08E85489:
    .incbin "baserom.gba", 0xE85489, 0x4
    .global gDataPtr_08E8548D
gDataPtr_08E8548D:
    .incbin "baserom.gba", 0xE8548D, 0xFA
    .global gDataPtr_08E85587
gDataPtr_08E85587:
    .incbin "baserom.gba", 0xE85587, 0x114
    .global gDataPtr_08E8569B
gDataPtr_08E8569B:
    .incbin "baserom.gba", 0xE8569B, 0x4
    .global gDataPtr_08E8569F
gDataPtr_08E8569F:
    .incbin "baserom.gba", 0xE8569F, 0x1EC
    .global gDataPtr_08E8588B
gDataPtr_08E8588B:
    .incbin "baserom.gba", 0xE8588B, 0x120
    .global gDataPtr_08E859AB
gDataPtr_08E859AB:
    .incbin "baserom.gba", 0xE859AB, 0x114
    .global gDataPtr_08E85ABF
gDataPtr_08E85ABF:
    .incbin "baserom.gba", 0xE85ABF, 0x97
    .global gDataPtr_08E85B56
gDataPtr_08E85B56:
    .incbin "baserom.gba", 0xE85B56, 0xBB
    .global gDataPtr_08E85C11
gDataPtr_08E85C11:
    .incbin "baserom.gba", 0xE85C11, 0x10
    .global gDataPtr_08E85C21
gDataPtr_08E85C21:
    .incbin "baserom.gba", 0xE85C21, 0x177
    .global gDataPtr_08E85D98
gDataPtr_08E85D98:
    .incbin "baserom.gba", 0xE85D98, 0x100
    .global gDataPtr_08E85E98
gDataPtr_08E85E98:
    .incbin "baserom.gba", 0xE85E98, 0x20C
    .global gDataPtr_08E860A4
gDataPtr_08E860A4:
    .incbin "baserom.gba", 0xE860A4, 0x1EB
    .global gDataPtr_08E8628F
gDataPtr_08E8628F:
    .incbin "baserom.gba", 0xE8628F, 0x95
    .global gDataPtr_08E86324
gDataPtr_08E86324:
    .4byte gDataPtr_08E84FFC
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E86330
gDataPtr_08E86330:
    .4byte gDataPtr_08E850FD
    .4byte gDataPtr_08E8633C
    .4byte gDataPtr_08E86348
    .global gDataPtr_08E8633C
gDataPtr_08E8633C:
    .4byte gDataPtr_08E85101
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E86348
gDataPtr_08E86348:
    .4byte gDataPtr_08E85369
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E86354
gDataPtr_08E86354:
    .4byte gDataPtr_08E85489
    .4byte gDataPtr_08E86360
    .4byte gDataPtr_08E8636C
    .global gDataPtr_08E86360
gDataPtr_08E86360:
    .4byte gDataPtr_08E8548D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E8636C
gDataPtr_08E8636C:
    .4byte gDataPtr_08E85587
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E86378
gDataPtr_08E86378:
    .4byte gDataPtr_08E8569B
    .4byte gDataPtr_08E86384
    .4byte gDataPtr_08E86390
    .global gDataPtr_08E86384
gDataPtr_08E86384:
    .4byte gDataPtr_08E8569F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E86390
gDataPtr_08E86390:
    .4byte gDataPtr_08E8588B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E8639C
gDataPtr_08E8639C:
    .4byte gDataPtr_08E859AB
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E863A8
gDataPtr_08E863A8:
    .4byte gDataPtr_08E85ABF
    .4byte gDataPtr_08E863B4
    .4byte gDataPtr_08E863C0
    .global gDataPtr_08E863B4
gDataPtr_08E863B4:
    .4byte gDataPtr_08E85B56
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E863C0
gDataPtr_08E863C0:
    .4byte gDataPtr_08E85C11
    .4byte gDataPtr_08F0404C
    .4byte gNullScript
    .global gDataPtr_08E863CC
gDataPtr_08E863CC:
    .4byte gDataPtr_08E85C21
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E863D8
gDataPtr_08E863D8:
    .4byte gDataPtr_08E85D98
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E863E4
gDataPtr_08E863E4:
    .4byte gDataPtr_08E85E98
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E863F0
gDataPtr_08E863F0:
    .4byte gDataPtr_08E860A4
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E863FC
gDataPtr_08E863FC:
    .4byte gDataPtr_08E8628F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E86408
gDataPtr_08E86408:
    .incbin "baserom.gba", 0xE86408, 0x3BB
    .global gDataPtr_08E867C3
gDataPtr_08E867C3:
    .incbin "baserom.gba", 0xE867C3, 0x4
    .global gDataPtr_08E867C7
gDataPtr_08E867C7:
    .incbin "baserom.gba", 0xE867C7, 0x2A7
    .global gDataPtr_08E86A6E
gDataPtr_08E86A6E:
    .incbin "baserom.gba", 0xE86A6E, 0xAC
    .global gDataPtr_08E86B1A
gDataPtr_08E86B1A:
    .incbin "baserom.gba", 0xE86B1A, 0xA4
    .global gDataPtr_08E86BBE
gDataPtr_08E86BBE:
    .incbin "baserom.gba", 0xE86BBE, 0x4
    .global gDataPtr_08E86BC2
gDataPtr_08E86BC2:
    .incbin "baserom.gba", 0xE86BC2, 0x223
    .global gDataPtr_08E86DE5
gDataPtr_08E86DE5:
    .incbin "baserom.gba", 0xE86DE5, 0x104
    .global gDataPtr_08E86EE9
gDataPtr_08E86EE9:
    .incbin "baserom.gba", 0xE86EE9, 0x114
    .global gDataPtr_08E86FFD
gDataPtr_08E86FFD:
    .incbin "baserom.gba", 0xE86FFD, 0xB2
    .global gDataPtr_08E870AF
gDataPtr_08E870AF:
    .incbin "baserom.gba", 0xE870AF, 0x16A
    .global gDataPtr_08E87219
gDataPtr_08E87219:
    .incbin "baserom.gba", 0xE87219, 0x1198
    .global gDataPtr_08E883B1
gDataPtr_08E883B1:
    .incbin "baserom.gba", 0xE883B1, 0x4
    .global gDataPtr_08E883B5
gDataPtr_08E883B5:
    .incbin "baserom.gba", 0xE883B5, 0x300
    .global gDataPtr_08E886B5
gDataPtr_08E886B5:
    .incbin "baserom.gba", 0xE886B5, 0x4
    .global gDataPtr_08E886B9
gDataPtr_08E886B9:
    .incbin "baserom.gba", 0xE886B9, 0x4
    .global gDataPtr_08E886BD
gDataPtr_08E886BD:
    .incbin "baserom.gba", 0xE886BD, 0x6DB
    .global gDataPtr_08E88D98
gDataPtr_08E88D98:
    .incbin "baserom.gba", 0xE88D98, 0x421
    .global gDataPtr_08E891B9
gDataPtr_08E891B9:
    .incbin "baserom.gba", 0xE891B9, 0x1C4
    .global gDataPtr_08E8937D
gDataPtr_08E8937D:
    .incbin "baserom.gba", 0xE8937D, 0x13A
    .global gDataPtr_08E894B7
gDataPtr_08E894B7:
    .incbin "baserom.gba", 0xE894B7, 0x1E1
    .global gDataPtr_08E89698
gDataPtr_08E89698:
    .incbin "baserom.gba", 0xE89698, 0x176
    .global gDataPtr_08E8980E
gDataPtr_08E8980E:
    .incbin "baserom.gba", 0xE8980E, 0x850
    .global gDataPtr_08E8A05E
gDataPtr_08E8A05E:
    .incbin "baserom.gba", 0xE8A05E, 0x528
    .global gDataPtr_08E8A586
gDataPtr_08E8A586:
    .incbin "baserom.gba", 0xE8A586, 0x8AF
    .global gDataPtr_08E8AE35
gDataPtr_08E8AE35:
    .incbin "baserom.gba", 0xE8AE35, 0x151
    .global gDataPtr_08E8AF86
gDataPtr_08E8AF86:
    .incbin "baserom.gba", 0xE8AF86, 0x586
    .global gDataPtr_08E8B50C
gDataPtr_08E8B50C:
    .incbin "baserom.gba", 0xE8B50C, 0x431
    .global gDataPtr_08E8B93D
gDataPtr_08E8B93D:
    .incbin "baserom.gba", 0xE8B93D, 0x1173
    .global gDataPtr_08E8CAB0
gDataPtr_08E8CAB0:
    .4byte gDataPtr_08E86408
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E8CABC
gDataPtr_08E8CABC:
    .4byte gDataPtr_08E867C3
    .4byte gDataPtr_08E8CAC8
    .4byte gDataPtr_08E8CAE0
    .global gDataPtr_08E8CAC8
gDataPtr_08E8CAC8:
    .4byte gDataPtr_08E867C7
    .4byte gDataPtr_08E8CAD4
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E8CAD4
gDataPtr_08E8CAD4:
    .4byte gDataPtr_08E86A6E
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E8CAE0
gDataPtr_08E8CAE0:
    .4byte gDataPtr_08E86B1A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E8CAEC
gDataPtr_08E8CAEC:
    .4byte gDataPtr_08E86BBE
    .4byte gDataPtr_08E8CAF8
    .4byte gDataPtr_08E8CB04
    .global gDataPtr_08E8CAF8
gDataPtr_08E8CAF8:
    .4byte gDataPtr_08E86BC2
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E8CB04
gDataPtr_08E8CB04:
    .4byte gDataPtr_08E86DE5
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E8CB10
gDataPtr_08E8CB10:
    .4byte gDataPtr_08E86EE9
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E8CB1C
gDataPtr_08E8CB1C:
    .4byte gDataPtr_08E86FFD
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E8CB28
gDataPtr_08E8CB28:
    .4byte gDataPtr_08E870AF
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E8CB34
gDataPtr_08E8CB34:
    .4byte gDataPtr_08E87219
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E8CB40
gDataPtr_08E8CB40:
    .4byte gDataPtr_08E883B1
    .4byte gDataPtr_08E8CB4C
    .4byte gNullScript
    .global gDataPtr_08E8CB4C
gDataPtr_08E8CB4C:
    .4byte gDataPtr_08E883B5
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E8CB58
gDataPtr_08E8CB58:
    .4byte gDataPtr_08E886B5
    .4byte gDataPtr_08E8CB70
    .4byte gDataPtr_08E8CB88
    .global gDataPtr_08E8CB64
gDataPtr_08E8CB64:
    .4byte gDataPtr_08E886B9
    .4byte gDataPtr_08E8CB70
    .4byte gDataPtr_08E8CB88
    .global gDataPtr_08E8CB70
gDataPtr_08E8CB70:
    .4byte gDataPtr_08E886BD
    .4byte gDataPtr_08E8CB7C
    .4byte gNullScript
    .global gDataPtr_08E8CB7C
gDataPtr_08E8CB7C:
    .4byte gDataPtr_08E88D98
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E8CB88
gDataPtr_08E8CB88:
    .4byte gDataPtr_08E891B9
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E8CB94
gDataPtr_08E8CB94:
    .4byte gDataPtr_08E8937D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E8CBA0
gDataPtr_08E8CBA0:
    .4byte gDataPtr_08E894B7
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E8CBAC
gDataPtr_08E8CBAC:
    .4byte gDataPtr_08E89698
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E8CBB8
gDataPtr_08E8CBB8:
    .4byte gDataPtr_08E8980E
    .4byte gDataPtr_08E8CBC4
    .4byte gNullScript
    .global gDataPtr_08E8CBC4
gDataPtr_08E8CBC4:
    .4byte gDataPtr_08E8A05E
    .4byte gDataPtr_08E8CBD0
    .4byte gNullScript
    .global gDataPtr_08E8CBD0
gDataPtr_08E8CBD0:
    .4byte gDataPtr_08E8A586
    .4byte gDataPtr_08E8CBDC
    .4byte gNullScript
    .global gDataPtr_08E8CBDC
gDataPtr_08E8CBDC:
    .4byte gDataPtr_08E8AE35
    .4byte gDataPtr_08E8CBE8
    .4byte gDataPtr_08E8CBF4
    .global gDataPtr_08E8CBE8
gDataPtr_08E8CBE8:
    .4byte gDataPtr_08E8AF86
    .4byte gDataPtr_08E8CC00
    .4byte gNullScript
    .global gDataPtr_08E8CBF4
gDataPtr_08E8CBF4:
    .4byte gDataPtr_08E8B50C
    .4byte gDataPtr_08E8CC00
    .4byte gNullScript
    .global gDataPtr_08E8CC00
gDataPtr_08E8CC00:
    .4byte gDataPtr_08E8B93D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E8CC0C
gDataPtr_08E8CC0C:
    .incbin "baserom.gba", 0xE8CC0C, 0x1EE
    .global gDataPtr_08E8CDFA
gDataPtr_08E8CDFA:
    .incbin "baserom.gba", 0xE8CDFA, 0x5A2
    .global gDataPtr_08E8D39C
gDataPtr_08E8D39C:
    .incbin "baserom.gba", 0xE8D39C, 0x643
    .global gDataPtr_08E8D9DF
gDataPtr_08E8D9DF:
    .incbin "baserom.gba", 0xE8D9DF, 0x398
    .global gDataPtr_08E8DD77
gDataPtr_08E8DD77:
    .incbin "baserom.gba", 0xE8DD77, 0x1D1
    .global gDataPtr_08E8DF48
gDataPtr_08E8DF48:
    .incbin "baserom.gba", 0xE8DF48, 0x1E0
    .global gDataPtr_08E8E128
gDataPtr_08E8E128:
    .incbin "baserom.gba", 0xE8E128, 0x27C
    .global gDataPtr_08E8E3A4
gDataPtr_08E8E3A4:
    .incbin "baserom.gba", 0xE8E3A4, 0x344
    .global gDataPtr_08E8E6E8
gDataPtr_08E8E6E8:
    .incbin "baserom.gba", 0xE8E6E8, 0x64F
    .global gDataPtr_08E8ED37
gDataPtr_08E8ED37:
    .incbin "baserom.gba", 0xE8ED37, 0x1E5
    .global gDataPtr_08E8EF1C
gDataPtr_08E8EF1C:
    .incbin "baserom.gba", 0xE8EF1C, 0x26
    .global gDataPtr_08E8EF42
gDataPtr_08E8EF42:
    .incbin "baserom.gba", 0xE8EF42, 0xAC5
    .global gDataPtr_08E8FA07
gDataPtr_08E8FA07:
    .incbin "baserom.gba", 0xE8FA07, 0x50
    .global gDataPtr_08E8FA57
gDataPtr_08E8FA57:
    .incbin "baserom.gba", 0xE8FA57, 0x25E
    .global gDataPtr_08E8FCB5
gDataPtr_08E8FCB5:
    .incbin "baserom.gba", 0xE8FCB5, 0x739
    .global gDataPtr_08E903EE
gDataPtr_08E903EE:
    .incbin "baserom.gba", 0xE903EE, 0xCC
    .global gDataPtr_08E904BA
gDataPtr_08E904BA:
    .incbin "baserom.gba", 0xE904BA, 0x470
    .global gDataPtr_08E9092A
gDataPtr_08E9092A:
    .incbin "baserom.gba", 0xE9092A, 0x1C8
    .global gDataPtr_08E90AF2
gDataPtr_08E90AF2:
    .incbin "baserom.gba", 0xE90AF2, 0x2CB
    .global gDataPtr_08E90DBD
gDataPtr_08E90DBD:
    .incbin "baserom.gba", 0xE90DBD, 0x1B7
    .global gDataPtr_08E90F74
gDataPtr_08E90F74:
    .incbin "baserom.gba", 0xE90F74, 0x2B0
    .global gDataPtr_08E91224
gDataPtr_08E91224:
    .incbin "baserom.gba", 0xE91224, 0x5D8
    .global gDataPtr_08E917FC
gDataPtr_08E917FC:
    .incbin "baserom.gba", 0xE917FC, 0xA
    .global gDataPtr_08E91806
gDataPtr_08E91806:
    .incbin "baserom.gba", 0xE91806, 0x48E
    .global gDataPtr_08E91C94
gDataPtr_08E91C94:
    .incbin "baserom.gba", 0xE91C94, 0x3BC
    .global gDataPtr_08E92050
gDataPtr_08E92050:
    .incbin "baserom.gba", 0xE92050, 0x114
    .global gDataPtr_08E92164
gDataPtr_08E92164:
    .incbin "baserom.gba", 0xE92164, 0x1AF
    .global gDataPtr_08E92313
gDataPtr_08E92313:
    .incbin "baserom.gba", 0xE92313, 0xED0
    .global gDataPtr_08E931E3
gDataPtr_08E931E3:
    .incbin "baserom.gba", 0xE931E3, 0xD7
    .global gDataPtr_08E932BA
gDataPtr_08E932BA:
    .incbin "baserom.gba", 0xE932BA, 0x4C8
    .global gDataPtr_08E93782
gDataPtr_08E93782:
    .incbin "baserom.gba", 0xE93782, 0xEA
    .global gDataPtr_08E9386C
gDataPtr_08E9386C:
    .incbin "baserom.gba", 0xE9386C, 0x21A
    .global gDataPtr_08E93A86
gDataPtr_08E93A86:
    .incbin "baserom.gba", 0xE93A86, 0x273
    .global gDataPtr_08E93CF9
gDataPtr_08E93CF9:
    .incbin "baserom.gba", 0xE93CF9, 0x4F1
    .global gDataPtr_08E941EA
gDataPtr_08E941EA:
    .incbin "baserom.gba", 0xE941EA, 0x55C
    .global gDataPtr_08E94746
gDataPtr_08E94746:
    .incbin "baserom.gba", 0xE94746, 0xB0
    .global gDataPtr_08E947F6
gDataPtr_08E947F6:
    .incbin "baserom.gba", 0xE947F6, 0x1AC
    .global gDataPtr_08E949A2
gDataPtr_08E949A2:
    .incbin "baserom.gba", 0xE949A2, 0x1F6
    .global gDataPtr_08E94B98
gDataPtr_08E94B98:
    .incbin "baserom.gba", 0xE94B98, 0x4
    .global gDataPtr_08E94B9C
gDataPtr_08E94B9C:
    .incbin "baserom.gba", 0xE94B9C, 0xCA
    .global gDataPtr_08E94C66
gDataPtr_08E94C66:
    .incbin "baserom.gba", 0xE94C66, 0x26
    .global gDataPtr_08E94C8C
gDataPtr_08E94C8C:
    .incbin "baserom.gba", 0xE94C8C, 0x20D
    .global gDataPtr_08E94E99
gDataPtr_08E94E99:
    .incbin "baserom.gba", 0xE94E99, 0x150
    .global gDataPtr_08E94FE9
gDataPtr_08E94FE9:
    .incbin "baserom.gba", 0xE94FE9, 0x2AB
    .global gDataPtr_08E95294
gDataPtr_08E95294:
    .4byte gDataPtr_08E8CC0C
    .4byte gDataPtr_08E952A0
    .4byte gDataPtr_08E952AC
    .global gDataPtr_08E952A0
gDataPtr_08E952A0:
    .4byte gDataPtr_08E8CDFA
    .4byte gDataPtr_08E952B8
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E952AC
gDataPtr_08E952AC:
    .4byte gDataPtr_08E8D39C
    .4byte gDataPtr_08E952B8
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E952B8
gDataPtr_08E952B8:
    .4byte gDataPtr_08E8D9DF
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E952C4
gDataPtr_08E952C4:
    .4byte gDataPtr_08E8DD77
    .4byte gDataPtr_08E952D0
    .4byte gDataPtr_08E952DC
    .global gDataPtr_08E952D0
gDataPtr_08E952D0:
    .4byte gDataPtr_08E8DF48
    .4byte gDataPtr_08E952E8
    .4byte gNullScript
    .global gDataPtr_08E952DC
gDataPtr_08E952DC:
    .4byte gDataPtr_08E8E128
    .4byte gDataPtr_08E952E8
    .4byte gNullScript
    .global gDataPtr_08E952E8
gDataPtr_08E952E8:
    .4byte gDataPtr_08E8E3A4
    .4byte gDataPtr_08F04250
    .4byte gNullScript
    .global gDataPtr_08E952F4
gDataPtr_08E952F4:
    .4byte gDataPtr_08E8E6E8
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E95300
gDataPtr_08E95300:
    .4byte gDataPtr_08E8ED37
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E9530C
gDataPtr_08E9530C:
    .4byte gDataPtr_08E8EF1C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E95318
gDataPtr_08E95318:
    .4byte gDataPtr_08E8EF42
    .4byte gDataPtr_08E95324
    .4byte gNullScript
    .global gDataPtr_08E95324
gDataPtr_08E95324:
    .4byte gDataPtr_08E8FA07
    .4byte gDataPtr_08E9533C
    .4byte gDataPtr_08E95330
    .global gDataPtr_08E95330
gDataPtr_08E95330:
    .4byte gDataPtr_08E8FA57
    .4byte gDataPtr_08E95324
    .4byte gNullScript
    .global gDataPtr_08E9533C
gDataPtr_08E9533C:
    .4byte gDataPtr_08E8FCB5
    .4byte gDataPtr_08E95348
    .4byte gNullScript
    .global gDataPtr_08E95348
gDataPtr_08E95348:
    .4byte gDataPtr_08E903EE
    .4byte gDataPtr_08E95354
    .4byte gDataPtr_08E95360
    .global gDataPtr_08E95354
gDataPtr_08E95354:
    .4byte gDataPtr_08E904BA
    .4byte gDataPtr_08E9536C
    .4byte gNullScript
    .global gDataPtr_08E95360
gDataPtr_08E95360:
    .4byte gDataPtr_08E9092A
    .4byte gDataPtr_08E9536C
    .4byte gNullScript
    .global gDataPtr_08E9536C
gDataPtr_08E9536C:
    .4byte gDataPtr_08E90AF2
    .4byte gDataPtr_08E95384
    .4byte gNullScript
    .global gDataPtr_08E95378
gDataPtr_08E95378:
    .4byte gDataPtr_08E90DBD
    .4byte gDataPtr_08E95384
    .4byte gDataPtr_08E95378
    .global gDataPtr_08E95384
gDataPtr_08E95384:
    .4byte gDataPtr_08E90F74
    .4byte gDataPtr_08E95390
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E95390
gDataPtr_08E95390:
    .4byte gDataPtr_08E91224
    .4byte gDataPtr_08E9539C
    .4byte gNullScript
    .global gDataPtr_08E9539C
gDataPtr_08E9539C:
    .4byte gDataPtr_08E917FC
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E953A8
gDataPtr_08E953A8:
    .4byte gDataPtr_08E91806
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E953B4
gDataPtr_08E953B4:
    .4byte gDataPtr_08E91C94
    .4byte gDataPtr_08E953C0
    .4byte gDataPtr_08E953CC
    .global gDataPtr_08E953C0
gDataPtr_08E953C0:
    .4byte gDataPtr_08E92050
    .4byte gDataPtr_08E953D8
    .4byte gNullScript
    .global gDataPtr_08E953CC
gDataPtr_08E953CC:
    .4byte gDataPtr_08E92164
    .4byte gDataPtr_08E953D8
    .4byte gNullScript
    .global gDataPtr_08E953D8
gDataPtr_08E953D8:
    .4byte gDataPtr_08E92313
    .4byte gDataPtr_08E953E4
    .4byte gNullScript
    .global gDataPtr_08E953E4
gDataPtr_08E953E4:
    .4byte gDataPtr_08E931E3
    .4byte gDataPtr_08E953F0
    .4byte gDataPtr_08E953F0
    .global gDataPtr_08E953F0
gDataPtr_08E953F0:
    .4byte gDataPtr_08E932BA
    .4byte gDataPtr_08E953FC
    .4byte gNullScript
    .global gDataPtr_08E953FC
gDataPtr_08E953FC:
    .4byte gDataPtr_08E93782
    .4byte gDataPtr_08E95408
    .4byte gDataPtr_08E95414
    .global gDataPtr_08E95408
gDataPtr_08E95408:
    .4byte gDataPtr_08E9386C
    .4byte gDataPtr_08E95420
    .4byte gNullScript
    .global gDataPtr_08E95414
gDataPtr_08E95414:
    .4byte gDataPtr_08E93A86
    .4byte gDataPtr_08E95420
    .4byte gNullScript
    .global gDataPtr_08E95420
gDataPtr_08E95420:
    .4byte gDataPtr_08E93CF9
    .4byte gDataPtr_08E9542C
    .4byte gNullScript
    .global gDataPtr_08E9542C
gDataPtr_08E9542C:
    .4byte gDataPtr_08E941EA
    .4byte gDataPtr_08E95438
    .4byte gNullScript
    .global gDataPtr_08E95438
gDataPtr_08E95438:
    .4byte gDataPtr_08E94746
    .4byte gDataPtr_08E95444
    .4byte gDataPtr_08E95450
    .global gDataPtr_08E95444
gDataPtr_08E95444:
    .4byte gDataPtr_08E947F6
    .4byte gDataPtr_08E9545C
    .4byte gNullScript
    .global gDataPtr_08E95450
gDataPtr_08E95450:
    .4byte gDataPtr_08E949A2
    .4byte gDataPtr_08E9545C
    .4byte gNullScript
    .global gDataPtr_08E9545C
gDataPtr_08E9545C:
    .4byte gDataPtr_08E94B98
    .4byte gDataPtr_08F04250
    .4byte gNullScript
    .global gDataPtr_08E95468
gDataPtr_08E95468:
    .4byte gDataPtr_08E94B9C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E95474
gDataPtr_08E95474:
    .4byte gDataPtr_08E94C66
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E95480
gDataPtr_08E95480:
    .4byte gDataPtr_08E94C8C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E9548C
gDataPtr_08E9548C:
    .4byte gDataPtr_08E94E99
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E95498
gDataPtr_08E95498:
    .4byte gDataPtr_08E94FE9
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E954A4
gDataPtr_08E954A4:
    .incbin "baserom.gba", 0xE954A4, 0x602
    .global gDataPtr_08E95AA6
gDataPtr_08E95AA6:
    .incbin "baserom.gba", 0xE95AA6, 0x1C
    .global gDataPtr_08E95AC2
gDataPtr_08E95AC2:
    .incbin "baserom.gba", 0xE95AC2, 0xD4
    .global gDataPtr_08E95B96
gDataPtr_08E95B96:
    .incbin "baserom.gba", 0xE95B96, 0x132
    .global gDataPtr_08E95CC8
gDataPtr_08E95CC8:
    .incbin "baserom.gba", 0xE95CC8, 0x11C
    .global gDataPtr_08E95DE4
gDataPtr_08E95DE4:
    .incbin "baserom.gba", 0xE95DE4, 0xCA
    .global gDataPtr_08E95EAE
gDataPtr_08E95EAE:
    .incbin "baserom.gba", 0xE95EAE, 0x194
    .global gDataPtr_08E96042
gDataPtr_08E96042:
    .incbin "baserom.gba", 0xE96042, 0x2C5
    .global gDataPtr_08E96307
gDataPtr_08E96307:
    .incbin "baserom.gba", 0xE96307, 0xF3
    .global gDataPtr_08E963FA
gDataPtr_08E963FA:
    .incbin "baserom.gba", 0xE963FA, 0x110
    .global gDataPtr_08E9650A
gDataPtr_08E9650A:
    .incbin "baserom.gba", 0xE9650A, 0x4
    .global gDataPtr_08E9650E
gDataPtr_08E9650E:
    .incbin "baserom.gba", 0xE9650E, 0x4
    .global gDataPtr_08E96512
gDataPtr_08E96512:
    .incbin "baserom.gba", 0xE96512, 0xEE1
    .global gDataPtr_08E973F3
gDataPtr_08E973F3:
    .incbin "baserom.gba", 0xE973F3, 0x4
    .global gDataPtr_08E973F7
gDataPtr_08E973F7:
    .incbin "baserom.gba", 0xE973F7, 0x246
    .global gDataPtr_08E9763D
gDataPtr_08E9763D:
    .incbin "baserom.gba", 0xE9763D, 0xDF
    .global gDataPtr_08E9771C
gDataPtr_08E9771C:
    .incbin "baserom.gba", 0xE9771C, 0x171
    .global gDataPtr_08E9788D
gDataPtr_08E9788D:
    .incbin "baserom.gba", 0xE9788D, 0x1A9
    .global gDataPtr_08E97A36
gDataPtr_08E97A36:
    .incbin "baserom.gba", 0xE97A36, 0x112
    .global gDataPtr_08E97B48
gDataPtr_08E97B48:
    .incbin "baserom.gba", 0xE97B48, 0x2C9
    .global gDataPtr_08E97E11
gDataPtr_08E97E11:
    .incbin "baserom.gba", 0xE97E11, 0x173
    .global gDataPtr_08E97F84
gDataPtr_08E97F84:
    .incbin "baserom.gba", 0xE97F84, 0x1C0
    .global gDataPtr_08E98144
gDataPtr_08E98144:
    .4byte gDataPtr_08E954A4
    .4byte gDataPtr_08E98150
    .4byte gNullScript
    .global gDataPtr_08E98150
gDataPtr_08E98150:
    .4byte gDataPtr_08E95AA6
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E9815C
gDataPtr_08E9815C:
    .4byte gDataPtr_08E95AC2
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E98168
gDataPtr_08E98168:
    .4byte gDataPtr_08E95B96
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E98174
gDataPtr_08E98174:
    .4byte gDataPtr_08E95CC8
    .4byte gDataPtr_08E98180
    .4byte gDataPtr_08E9818C
    .global gDataPtr_08E98180
gDataPtr_08E98180:
    .4byte gDataPtr_08E95DE4
    .4byte gDataPtr_08E98198
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08E9818C
gDataPtr_08E9818C:
    .4byte gDataPtr_08E95EAE
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E98198
gDataPtr_08E98198:
    .4byte gDataPtr_08E96042
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E981A4
gDataPtr_08E981A4:
    .4byte gDataPtr_08E96307
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E981B0
gDataPtr_08E981B0:
    .4byte gDataPtr_08E963FA
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E981BC
gDataPtr_08E981BC:
    .4byte gDataPtr_08E9650A
    .4byte gDataPtr_08E98174
    .4byte gDataPtr_08E981A4
    .global gDataPtr_08E981C8
gDataPtr_08E981C8:
    .4byte gDataPtr_08E9650E
    .4byte gDataPtr_08E98174
    .4byte gDataPtr_08E981B0
    .global gDataPtr_08E981D4
gDataPtr_08E981D4:
    .4byte gDataPtr_08E96512
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E981E0
gDataPtr_08E981E0:
    .4byte gDataPtr_08E973F3
    .4byte gDataPtr_08E981EC
    .4byte gDataPtr_08E981F8
    .global gDataPtr_08E981EC
gDataPtr_08E981EC:
    .4byte gDataPtr_08E973F7
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E981F8
gDataPtr_08E981F8:
    .4byte gDataPtr_08E9763D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E98204
gDataPtr_08E98204:
    .4byte gDataPtr_08E9771C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E98210
gDataPtr_08E98210:
    .4byte gDataPtr_08E9788D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E9821C
gDataPtr_08E9821C:
    .4byte gDataPtr_08E97A36
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E98228
gDataPtr_08E98228:
    .4byte gDataPtr_08E97B48
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E98234
gDataPtr_08E98234:
    .4byte gDataPtr_08E97E11
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E98240
gDataPtr_08E98240:
    .4byte gDataPtr_08E97F84
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E9824C
gDataPtr_08E9824C:
    .incbin "baserom.gba", 0xE9824C, 0xFA
    .global gDataPtr_08E98346
gDataPtr_08E98346:
    .incbin "baserom.gba", 0xE98346, 0x27E
    .global gDataPtr_08E985C4
gDataPtr_08E985C4:
    .incbin "baserom.gba", 0xE985C4, 0xE8
    .global gDataPtr_08E986AC
gDataPtr_08E986AC:
    .incbin "baserom.gba", 0xE986AC, 0x2DA
    .global gDataPtr_08E98986
gDataPtr_08E98986:
    .incbin "baserom.gba", 0xE98986, 0x4
    .global gDataPtr_08E9898A
gDataPtr_08E9898A:
    .incbin "baserom.gba", 0xE9898A, 0x271
    .global gDataPtr_08E98BFB
gDataPtr_08E98BFB:
    .incbin "baserom.gba", 0xE98BFB, 0x19E
    .global gDataPtr_08E98D99
gDataPtr_08E98D99:
    .incbin "baserom.gba", 0xE98D99, 0xFF
    .global gDataPtr_08E98E98
gDataPtr_08E98E98:
    .incbin "baserom.gba", 0xE98E98, 0x183
    .global gDataPtr_08E9901B
gDataPtr_08E9901B:
    .incbin "baserom.gba", 0xE9901B, 0x62
    .global gDataPtr_08E9907D
gDataPtr_08E9907D:
    .incbin "baserom.gba", 0xE9907D, 0x339
    .global gDataPtr_08E993B6
gDataPtr_08E993B6:
    .incbin "baserom.gba", 0xE993B6, 0x121
    .global gDataPtr_08E994D7
gDataPtr_08E994D7:
    .incbin "baserom.gba", 0xE994D7, 0xB1
    .global gDataPtr_08E99588
gDataPtr_08E99588:
    .4byte gDataPtr_08E9824C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E99594
gDataPtr_08E99594:
    .4byte gDataPtr_08E98346
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E995A0
gDataPtr_08E995A0:
    .4byte gDataPtr_08E985C4
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E995AC
gDataPtr_08E995AC:
    .4byte gDataPtr_08E986AC
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E995B8
gDataPtr_08E995B8:
    .4byte gDataPtr_08E98986
    .4byte gDataPtr_08E995C4
    .4byte gDataPtr_08E995D0
    .global gDataPtr_08E995C4
gDataPtr_08E995C4:
    .4byte gDataPtr_08E9898A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E995D0
gDataPtr_08E995D0:
    .4byte gDataPtr_08E98BFB
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E995DC
gDataPtr_08E995DC:
    .4byte gDataPtr_08E98D99
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E995E8
gDataPtr_08E995E8:
    .4byte gDataPtr_08E98E98
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E995F4
gDataPtr_08E995F4:
    .4byte gDataPtr_08E9901B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E99600
gDataPtr_08E99600:
    .4byte gDataPtr_08E9907D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E9960C
gDataPtr_08E9960C:
    .4byte gDataPtr_08E993B6
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E99618
gDataPtr_08E99618:
    .4byte gDataPtr_08E994D7
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08E99624
gDataPtr_08E99624:
    .incbin "baserom.gba", 0xE99624, 0x129C
    .global gDataPtr_08E9A8C0
gDataPtr_08E9A8C0:
    .incbin "baserom.gba", 0xE9A8C0, 0x1F9
    .global gDataPtr_08E9AAB9
gDataPtr_08E9AAB9:
    .incbin "baserom.gba", 0xE9AAB9, 0x470
    .global gDataPtr_08E9AF29
gDataPtr_08E9AF29:
    .incbin "baserom.gba", 0xE9AF29, 0x65B
    .global gDataPtr_08E9B584
gDataPtr_08E9B584:
    .incbin "baserom.gba", 0xE9B584, 0x4
    .global gDataPtr_08E9B588
gDataPtr_08E9B588:
    .incbin "baserom.gba", 0xE9B588, 0x4
    .global gDataPtr_08E9B58C
gDataPtr_08E9B58C:
    .incbin "baserom.gba", 0xE9B58C, 0x4
    .global gDataPtr_08E9B590
gDataPtr_08E9B590:
    .incbin "baserom.gba", 0xE9B590, 0x4
    .global gDataPtr_08E9B594
gDataPtr_08E9B594:
    .incbin "baserom.gba", 0xE9B594, 0x1EA
    .global gDataPtr_08E9B77E
gDataPtr_08E9B77E:
    .incbin "baserom.gba", 0xE9B77E, 0x55
    .global gDataPtr_08E9B7D3
gDataPtr_08E9B7D3:
    .incbin "baserom.gba", 0xE9B7D3, 0x2A8
    .global gDataPtr_08E9BA7B
gDataPtr_08E9BA7B:
    .incbin "baserom.gba", 0xE9BA7B, 0x435
    .global gDataPtr_08E9BEB0
gDataPtr_08E9BEB0:
    .incbin "baserom.gba", 0xE9BEB0, 0x19B
    .global gDataPtr_08E9C04B
gDataPtr_08E9C04B:
    .incbin "baserom.gba", 0xE9C04B, 0xBD
    .global gDataPtr_08E9C108
gDataPtr_08E9C108:
    .incbin "baserom.gba", 0xE9C108, 0x20D
    .global gDataPtr_08E9C315
gDataPtr_08E9C315:
    .incbin "baserom.gba", 0xE9C315, 0x3FA
    .global gDataPtr_08E9C70F
gDataPtr_08E9C70F:
    .incbin "baserom.gba", 0xE9C70F, 0x1DD
    .global gDataPtr_08E9C8EC
gDataPtr_08E9C8EC:
    .incbin "baserom.gba", 0xE9C8EC, 0x4
    .global gDataPtr_08E9C8F0
gDataPtr_08E9C8F0:
    .incbin "baserom.gba", 0xE9C8F0, 0x237
    .global gDataPtr_08E9CB27
gDataPtr_08E9CB27:
    .incbin "baserom.gba", 0xE9CB27, 0x7C
    .global gDataPtr_08E9CBA3
gDataPtr_08E9CBA3:
    .incbin "baserom.gba", 0xE9CBA3, 0x1D7
    .global gDataPtr_08E9CD7A
gDataPtr_08E9CD7A:
    .incbin "baserom.gba", 0xE9CD7A, 0x115
    .global gDataPtr_08E9CE8F
gDataPtr_08E9CE8F:
    .incbin "baserom.gba", 0xE9CE8F, 0x253
    .global gDataPtr_08E9D0E2
gDataPtr_08E9D0E2:
    .incbin "baserom.gba", 0xE9D0E2, 0x1D7
    .global gDataPtr_08E9D2B9
gDataPtr_08E9D2B9:
    .incbin "baserom.gba", 0xE9D2B9, 0x110
    .global gDataPtr_08E9D3C9
gDataPtr_08E9D3C9:
    .incbin "baserom.gba", 0xE9D3C9, 0x10E
    .global gDataPtr_08E9D4D7
gDataPtr_08E9D4D7:
    .incbin "baserom.gba", 0xE9D4D7, 0x105
    .global gDataPtr_08E9D5DC
gDataPtr_08E9D5DC:
    .incbin "baserom.gba", 0xE9D5DC, 0x4
    .global gDataPtr_08E9D5E0
gDataPtr_08E9D5E0:
    .incbin "baserom.gba", 0xE9D5E0, 0x1DA
    .global gDataPtr_08E9D7BA
gDataPtr_08E9D7BA:
    .incbin "baserom.gba", 0xE9D7BA, 0xAA
    .global gDataPtr_08E9D864
gDataPtr_08E9D864:
    .incbin "baserom.gba", 0xE9D864, 0xD4
    .global gDataPtr_08E9D938
gDataPtr_08E9D938:
    .incbin "baserom.gba", 0xE9D938, 0xB61
    .global gDataPtr_08E9E499
gDataPtr_08E9E499:
    .incbin "baserom.gba", 0xE9E499, 0x2B7
    .global gDataPtr_08E9E750
gDataPtr_08E9E750:
    .incbin "baserom.gba", 0xE9E750, 0x40A
    .global gDataPtr_08E9EB5A
gDataPtr_08E9EB5A:
    .incbin "baserom.gba", 0xE9EB5A, 0x3D7
    .global gDataPtr_08E9EF31
gDataPtr_08E9EF31:
    .incbin "baserom.gba", 0xE9EF31, 0xD8
    .global gDataPtr_08E9F009
gDataPtr_08E9F009:
    .incbin "baserom.gba", 0xE9F009, 0x1F6
    .global gDataPtr_08E9F1FF
gDataPtr_08E9F1FF:
    .incbin "baserom.gba", 0xE9F1FF, 0x624
    .global gDataPtr_08E9F823
gDataPtr_08E9F823:
    .incbin "baserom.gba", 0xE9F823, 0x118
    .global gDataPtr_08E9F93B
gDataPtr_08E9F93B:
    .incbin "baserom.gba", 0xE9F93B, 0xEC
    .global gDataPtr_08E9FA27
gDataPtr_08E9FA27:
    .incbin "baserom.gba", 0xE9FA27, 0x211
    .global gDataPtr_08E9FC38
gDataPtr_08E9FC38:
    .incbin "baserom.gba", 0xE9FC38, 0x10D
    .global gDataPtr_08E9FD45
gDataPtr_08E9FD45:
    .incbin "baserom.gba", 0xE9FD45, 0x21F
    .global gDataPtr_08E9FF64
gDataPtr_08E9FF64:
    .incbin "baserom.gba", 0xE9FF64, 0xE1
    .global gDataPtr_08EA0045
gDataPtr_08EA0045:
    .incbin "baserom.gba", 0xEA0045, 0x4
    .global gDataPtr_08EA0049
gDataPtr_08EA0049:
    .incbin "baserom.gba", 0xEA0049, 0x52A
    .global gDataPtr_08EA0573
gDataPtr_08EA0573:
    .incbin "baserom.gba", 0xEA0573, 0x790
    .global gDataPtr_08EA0D03
gDataPtr_08EA0D03:
    .incbin "baserom.gba", 0xEA0D03, 0x4
    .global gDataPtr_08EA0D07
gDataPtr_08EA0D07:
    .incbin "baserom.gba", 0xEA0D07, 0x372
    .global gDataPtr_08EA1079
gDataPtr_08EA1079:
    .incbin "baserom.gba", 0xEA1079, 0x6C1
    .global gDataPtr_08EA173A
gDataPtr_08EA173A:
    .incbin "baserom.gba", 0xEA173A, 0x419
    .global gDataPtr_08EA1B53
gDataPtr_08EA1B53:
    .incbin "baserom.gba", 0xEA1B53, 0x12B
    .global gDataPtr_08EA1C7E
gDataPtr_08EA1C7E:
    .incbin "baserom.gba", 0xEA1C7E, 0x35A
    .global gDataPtr_08EA1FD8
gDataPtr_08EA1FD8:
    .incbin "baserom.gba", 0xEA1FD8, 0x4
    .global gDataPtr_08EA1FDC
gDataPtr_08EA1FDC:
    .incbin "baserom.gba", 0xEA1FDC, 0xE3
    .global gDataPtr_08EA20BF
gDataPtr_08EA20BF:
    .incbin "baserom.gba", 0xEA20BF, 0x36D
    .global gDataPtr_08EA242C
gDataPtr_08EA242C:
    .incbin "baserom.gba", 0xEA242C, 0x1B0
    .global gDataPtr_08EA25DC
gDataPtr_08EA25DC:
    .incbin "baserom.gba", 0xEA25DC, 0x1E8
    .global gDataPtr_08EA27C4
gDataPtr_08EA27C4:
    .incbin "baserom.gba", 0xEA27C4, 0x4
    .global gDataPtr_08EA27C8
gDataPtr_08EA27C8:
    .incbin "baserom.gba", 0xEA27C8, 0x66
    .global gDataPtr_08EA282E
gDataPtr_08EA282E:
    .incbin "baserom.gba", 0xEA282E, 0xF6
    .global gDataPtr_08EA2924
gDataPtr_08EA2924:
    .incbin "baserom.gba", 0xEA2924, 0x8F
    .global gDataPtr_08EA29B3
gDataPtr_08EA29B3:
    .incbin "baserom.gba", 0xEA29B3, 0x11B6
    .global gDataPtr_08EA3B69
gDataPtr_08EA3B69:
    .incbin "baserom.gba", 0xEA3B69, 0xF
    .global gDataPtr_08EA3B78
gDataPtr_08EA3B78:
    .4byte gDataPtr_08E99624
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3B84
gDataPtr_08EA3B84:
    .4byte gDataPtr_08E9A8C0
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3B90
gDataPtr_08EA3B90:
    .4byte gDataPtr_08E9AAB9
    .4byte gDataPtr_08EA3B9C
    .4byte gNullScript
    .global gDataPtr_08EA3B9C
gDataPtr_08EA3B9C:
    .4byte gDataPtr_08E9AF29
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3BA8
gDataPtr_08EA3BA8:
    .4byte gDataPtr_08E9B584
    .4byte gDataPtr_08EA3BD8
    .4byte gDataPtr_08EA3BC0
    .global gDataPtr_08EA3BB4
gDataPtr_08EA3BB4:
    .4byte gDataPtr_08E9B588
    .4byte gDataPtr_08EA3BD8
    .4byte gDataPtr_08EA3BCC
    .global gDataPtr_08EA3BC0
gDataPtr_08EA3BC0:
    .4byte gDataPtr_08E9B58C
    .4byte gDataPtr_08EA3C2C
    .4byte gDataPtr_08EA3C38
    .global gDataPtr_08EA3BCC
gDataPtr_08EA3BCC:
    .4byte gDataPtr_08E9B590
    .4byte gDataPtr_08EA3C2C
    .4byte gDataPtr_08EA3C44
    .global gDataPtr_08EA3BD8
gDataPtr_08EA3BD8:
    .4byte gDataPtr_08E9B594
    .4byte gDataPtr_08EA3BE4
    .4byte gNullScript
    .global gDataPtr_08EA3BE4
gDataPtr_08EA3BE4:
    .4byte gDataPtr_08E9B77E
    .4byte gDataPtr_08EA3BFC
    .4byte gDataPtr_08EA3BF0
    .global gDataPtr_08EA3BF0
gDataPtr_08EA3BF0:
    .4byte gDataPtr_08E9B7D3
    .4byte gDataPtr_08EA3BE4
    .4byte gNullScript
    .global gDataPtr_08EA3BFC
gDataPtr_08EA3BFC:
    .4byte gDataPtr_08E9BA7B
    .4byte gDataPtr_08EA3C08
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EA3C08
gDataPtr_08EA3C08:
    .4byte gDataPtr_08E9BEB0
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3C14
gDataPtr_08EA3C14:
    .4byte gDataPtr_08E9C04B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3C20
gDataPtr_08EA3C20:
    .4byte gDataPtr_08E9C108
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3C2C
gDataPtr_08EA3C2C:
    .4byte gDataPtr_08E9C315
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3C38
gDataPtr_08EA3C38:
    .4byte gDataPtr_08E9C70F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3C44
gDataPtr_08EA3C44:
    .4byte gDataPtr_08E9C8EC
    .4byte gDataPtr_08EA3C50
    .4byte gDataPtr_08EA3C68
    .global gDataPtr_08EA3C50
gDataPtr_08EA3C50:
    .4byte gDataPtr_08E9C8F0
    .4byte gDataPtr_08EA3C5C
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EA3C5C
gDataPtr_08EA3C5C:
    .4byte gDataPtr_08E9CB27
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3C68
gDataPtr_08EA3C68:
    .4byte gDataPtr_08E9CBA3
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3C74
gDataPtr_08EA3C74:
    .4byte gDataPtr_08E9CD7A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3C80
gDataPtr_08EA3C80:
    .4byte gDataPtr_08E9CE8F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3C8C
gDataPtr_08EA3C8C:
    .4byte gDataPtr_08E9D0E2
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3C98
gDataPtr_08EA3C98:
    .4byte gDataPtr_08E9D2B9
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3CA4
gDataPtr_08EA3CA4:
    .4byte gDataPtr_08E9D3C9
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3CB0
gDataPtr_08EA3CB0:
    .4byte gDataPtr_08E9D4D7
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3CBC
gDataPtr_08EA3CBC:
    .4byte gDataPtr_08E9D5DC
    .4byte gDataPtr_08EA3CC8
    .4byte gDataPtr_08EA3CE0
    .global gDataPtr_08EA3CC8
gDataPtr_08EA3CC8:
    .4byte gDataPtr_08E9D5E0
    .4byte gDataPtr_08EA3CD4
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EA3CD4
gDataPtr_08EA3CD4:
    .4byte gDataPtr_08E9D7BA
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3CE0
gDataPtr_08EA3CE0:
    .4byte gDataPtr_08E9D864
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3CEC
gDataPtr_08EA3CEC:
    .4byte gDataPtr_08E9D938
    .4byte gDataPtr_08EA3CF8
    .4byte gDataPtr_08EA3D04
    .global gDataPtr_08EA3CF8
gDataPtr_08EA3CF8:
    .4byte gDataPtr_08E9E499
    .4byte gDataPtr_08EA3D10
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EA3D04
gDataPtr_08EA3D04:
    .4byte gDataPtr_08E9E750
    .4byte gDataPtr_08EA3D10
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EA3D10
gDataPtr_08EA3D10:
    .4byte gDataPtr_08E9EB5A
    .4byte gDataPtr_08EA3D1C
    .4byte gDataPtr_08EA3D28
    .global gDataPtr_08EA3D1C
gDataPtr_08EA3D1C:
    .4byte gDataPtr_08E9EF31
    .4byte gDataPtr_08EA3D34
    .4byte gNullScript
    .global gDataPtr_08EA3D28
gDataPtr_08EA3D28:
    .4byte gDataPtr_08E9F009
    .4byte gDataPtr_08EA3D34
    .4byte gNullScript
    .global gDataPtr_08EA3D34
gDataPtr_08EA3D34:
    .4byte gDataPtr_08E9F1FF
    .4byte gDataPtr_08EA3D4C
    .4byte gDataPtr_08EA3D40
    .global gDataPtr_08EA3D40
gDataPtr_08EA3D40:
    .4byte gDataPtr_08E9F823
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3D4C
gDataPtr_08EA3D4C:
    .4byte gDataPtr_08E9F93B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3D58
gDataPtr_08EA3D58:
    .4byte gDataPtr_08E9FA27
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3D64
gDataPtr_08EA3D64:
    .4byte gDataPtr_08E9FC38
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3D70
gDataPtr_08EA3D70:
    .4byte gDataPtr_08E9FD45
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3D7C
gDataPtr_08EA3D7C:
    .4byte gDataPtr_08E9FF64
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3D88
gDataPtr_08EA3D88:
    .4byte gDataPtr_08EA0045
    .4byte gDataPtr_08EA3D94
    .4byte gDataPtr_08EA3DA0
    .global gDataPtr_08EA3D94
gDataPtr_08EA3D94:
    .4byte gDataPtr_08EA0049
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3DA0
gDataPtr_08EA3DA0:
    .4byte gDataPtr_08EA0573
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3DAC
gDataPtr_08EA3DAC:
    .4byte gDataPtr_08EA0D03
    .4byte gDataPtr_08EA3DB8
    .4byte gDataPtr_08EA3DD0
    .global gDataPtr_08EA3DB8
gDataPtr_08EA3DB8:
    .4byte gDataPtr_08EA0D07
    .4byte gDataPtr_08EA3DC4
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EA3DC4
gDataPtr_08EA3DC4:
    .4byte gDataPtr_08EA1079
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3DD0
gDataPtr_08EA3DD0:
    .4byte gDataPtr_08EA173A
    .4byte gDataPtr_08EA3DDC
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EA3DDC
gDataPtr_08EA3DDC:
    .4byte gDataPtr_08EA1B53
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3DE8
gDataPtr_08EA3DE8:
    .4byte gDataPtr_08EA1C7E
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3DF4
gDataPtr_08EA3DF4:
    .4byte gDataPtr_08EA1FD8
    .4byte gDataPtr_08EA3E00
    .4byte gDataPtr_08EA3E18
    .global gDataPtr_08EA3E00
gDataPtr_08EA3E00:
    .4byte gDataPtr_08EA1FDC
    .4byte gDataPtr_08EA3E0C
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EA3E0C
gDataPtr_08EA3E0C:
    .4byte gDataPtr_08EA20BF
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3E18
gDataPtr_08EA3E18:
    .4byte gDataPtr_08EA242C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3E24
gDataPtr_08EA3E24:
    .4byte gDataPtr_08EA25DC
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3E30
gDataPtr_08EA3E30:
    .4byte gDataPtr_08EA27C4
    .4byte gDataPtr_08EA3E3C
    .4byte gDataPtr_08EA3E54
    .global gDataPtr_08EA3E3C
gDataPtr_08EA3E3C:
    .4byte gDataPtr_08EA27C8
    .4byte gDataPtr_08EA3E48
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EA3E48
gDataPtr_08EA3E48:
    .4byte gDataPtr_08EA282E
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3E54
gDataPtr_08EA3E54:
    .4byte gDataPtr_08EA2924
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3E60
gDataPtr_08EA3E60:
    .4byte gDataPtr_08EA29B3
    .4byte gDataPtr_08EA3E6C
    .4byte gNullScript
    .global gDataPtr_08EA3E6C
gDataPtr_08EA3E6C:
    .4byte gDataPtr_08EA3B69
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA3E78
gDataPtr_08EA3E78:
    .incbin "baserom.gba", 0xEA3E78, 0x4
    .global gDataPtr_08EA3E7C
gDataPtr_08EA3E7C:
    .incbin "baserom.gba", 0xEA3E7C, 0x4
    .global gDataPtr_08EA3E80
gDataPtr_08EA3E80:
    .incbin "baserom.gba", 0xEA3E80, 0x297
    .global gDataPtr_08EA4117
gDataPtr_08EA4117:
    .incbin "baserom.gba", 0xEA4117, 0xC4
    .global gDataPtr_08EA41DB
gDataPtr_08EA41DB:
    .incbin "baserom.gba", 0xEA41DB, 0x43
    .global gDataPtr_08EA421E
gDataPtr_08EA421E:
    .incbin "baserom.gba", 0xEA421E, 0x4D3
    .global gDataPtr_08EA46F1
gDataPtr_08EA46F1:
    .incbin "baserom.gba", 0xEA46F1, 0x3D6
    .global gDataPtr_08EA4AC7
gDataPtr_08EA4AC7:
    .incbin "baserom.gba", 0xEA4AC7, 0x261
    .global gDataPtr_08EA4D28
gDataPtr_08EA4D28:
    .incbin "baserom.gba", 0xEA4D28, 0x1F4
    .global gDataPtr_08EA4F1C
gDataPtr_08EA4F1C:
    .4byte gDataPtr_08EA3E78
    .4byte gDataPtr_08EA4F34
    .4byte gDataPtr_08EA4F70
    .global gDataPtr_08EA4F28
gDataPtr_08EA4F28:
    .4byte gDataPtr_08EA3E7C
    .4byte gDataPtr_08EA4F34
    .4byte gDataPtr_08EA4F7C
    .global gDataPtr_08EA4F34
gDataPtr_08EA4F34:
    .4byte gDataPtr_08EA3E80
    .4byte gDataPtr_08EA4F40
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EA4F40
gDataPtr_08EA4F40:
    .4byte gDataPtr_08EA4117
    .4byte gDataPtr_08EA4F4C
    .4byte gNullScript
    .global gDataPtr_08EA4F4C
gDataPtr_08EA4F4C:
    .4byte gDataPtr_08EA41DB
    .4byte gDataPtr_08EA4F58
    .4byte gNullScript
    .global gDataPtr_08EA4F58
gDataPtr_08EA4F58:
    .4byte gDataPtr_08EA421E
    .4byte gDataPtr_08EA4F64
    .4byte gNullScript
    .global gDataPtr_08EA4F64
gDataPtr_08EA4F64:
    .4byte gDataPtr_08EA46F1
    .4byte gDataPtr_08F04250
    .4byte gNullScript
    .global gDataPtr_08EA4F70
gDataPtr_08EA4F70:
    .4byte gDataPtr_08EA4AC7
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA4F7C
gDataPtr_08EA4F7C:
    .4byte gDataPtr_08EA4D28
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA4F88
gDataPtr_08EA4F88:
    .incbin "baserom.gba", 0xEA4F88, 0x17D
    .global gDataPtr_08EA5105
gDataPtr_08EA5105:
    .incbin "baserom.gba", 0xEA5105, 0x154
    .global gDataPtr_08EA5259
gDataPtr_08EA5259:
    .incbin "baserom.gba", 0xEA5259, 0xC30
    .global gDataPtr_08EA5E89
gDataPtr_08EA5E89:
    .incbin "baserom.gba", 0xEA5E89, 0x5B7
    .global gDataPtr_08EA6440
gDataPtr_08EA6440:
    .incbin "baserom.gba", 0xEA6440, 0x107
    .global gDataPtr_08EA6547
gDataPtr_08EA6547:
    .incbin "baserom.gba", 0xEA6547, 0x1B7
    .global gDataPtr_08EA66FE
gDataPtr_08EA66FE:
    .incbin "baserom.gba", 0xEA66FE, 0x1D6
    .global gDataPtr_08EA68D4
gDataPtr_08EA68D4:
    .incbin "baserom.gba", 0xEA68D4, 0xD0
    .global gDataPtr_08EA69A4
gDataPtr_08EA69A4:
    .4byte gDataPtr_08EA4F88
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA69B0
gDataPtr_08EA69B0:
    .4byte gDataPtr_08EA5105
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA69BC
gDataPtr_08EA69BC:
    .4byte gDataPtr_08EA5259
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA69C8
gDataPtr_08EA69C8:
    .4byte gDataPtr_08EA5E89
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA69D4
gDataPtr_08EA69D4:
    .4byte gDataPtr_08EA6440
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA69E0
gDataPtr_08EA69E0:
    .4byte gDataPtr_08EA6547
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA69EC
gDataPtr_08EA69EC:
    .4byte gDataPtr_08EA66FE
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA69F8
gDataPtr_08EA69F8:
    .4byte gDataPtr_08EA68D4
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EA6A04
gDataPtr_08EA6A04:
    .incbin "baserom.gba", 0xEA6A04, 0x35
    .global gDataPtr_08EA6A39
gDataPtr_08EA6A39:
    .incbin "baserom.gba", 0xEA6A39, 0x7
    .global gDataPtr_08EA6A40
gDataPtr_08EA6A40:
    .incbin "baserom.gba", 0xEA6A40, 0x7
    .global gDataPtr_08EA6A47
gDataPtr_08EA6A47:
    .incbin "baserom.gba", 0xEA6A47, 0x4
    .global gDataPtr_08EA6A4B
gDataPtr_08EA6A4B:
    .incbin "baserom.gba", 0xEA6A4B, 0xD0
    .global gDataPtr_08EA6B1B
gDataPtr_08EA6B1B:
    .incbin "baserom.gba", 0xEA6B1B, 0x4
    .global gDataPtr_08EA6B1F
gDataPtr_08EA6B1F:
    .incbin "baserom.gba", 0xEA6B1F, 0x122
    .global gDataPtr_08EA6C41
gDataPtr_08EA6C41:
    .incbin "baserom.gba", 0xEA6C41, 0x15E
    .global gDataPtr_08EA6D9F
gDataPtr_08EA6D9F:
    .incbin "baserom.gba", 0xEA6D9F, 0x143
    .global gDataPtr_08EA6EE2
gDataPtr_08EA6EE2:
    .incbin "baserom.gba", 0xEA6EE2, 0x820
    .global gDataPtr_08EA7702
gDataPtr_08EA7702:
    .incbin "baserom.gba", 0xEA7702, 0x304
    .global gDataPtr_08EA7A06
gDataPtr_08EA7A06:
    .incbin "baserom.gba", 0xEA7A06, 0x40D
    .global gDataPtr_08EA7E13
gDataPtr_08EA7E13:
    .incbin "baserom.gba", 0xEA7E13, 0xCF
    .global gDataPtr_08EA7EE2
gDataPtr_08EA7EE2:
    .incbin "baserom.gba", 0xEA7EE2, 0xF2
    .global gDataPtr_08EA7FD4
gDataPtr_08EA7FD4:
    .incbin "baserom.gba", 0xEA7FD4, 0x4
    .global gDataPtr_08EA7FD8
gDataPtr_08EA7FD8:
    .incbin "baserom.gba", 0xEA7FD8, 0x587
    .global gDataPtr_08EA855F
gDataPtr_08EA855F:
    .incbin "baserom.gba", 0xEA855F, 0x1D6
    .global gDataPtr_08EA8735
gDataPtr_08EA8735:
    .incbin "baserom.gba", 0xEA8735, 0x4
    .global gDataPtr_08EA8739
gDataPtr_08EA8739:
    .incbin "baserom.gba", 0xEA8739, 0x3F0
    .global gDataPtr_08EA8B29
gDataPtr_08EA8B29:
    .incbin "baserom.gba", 0xEA8B29, 0x739
    .global gDataPtr_08EA9262
gDataPtr_08EA9262:
    .incbin "baserom.gba", 0xEA9262, 0x2F3
    .global gDataPtr_08EA9555
gDataPtr_08EA9555:
    .incbin "baserom.gba", 0xEA9555, 0x18D
    .global gDataPtr_08EA96E2
gDataPtr_08EA96E2:
    .incbin "baserom.gba", 0xEA96E2, 0x136B
    .global gDataPtr_08EAAA4D
gDataPtr_08EAAA4D:
    .incbin "baserom.gba", 0xEAAA4D, 0x562
    .global gDataPtr_08EAAFAF
gDataPtr_08EAAFAF:
    .incbin "baserom.gba", 0xEAAFAF, 0x12E
    .global gDataPtr_08EAB0DD
gDataPtr_08EAB0DD:
    .incbin "baserom.gba", 0xEAB0DD, 0x85
    .global gDataPtr_08EAB162
gDataPtr_08EAB162:
    .incbin "baserom.gba", 0xEAB162, 0x1BB
    .global gDataPtr_08EAB31D
gDataPtr_08EAB31D:
    .incbin "baserom.gba", 0xEAB31D, 0x4
    .global gDataPtr_08EAB321
gDataPtr_08EAB321:
    .incbin "baserom.gba", 0xEAB321, 0x4
    .global gDataPtr_08EAB325
gDataPtr_08EAB325:
    .incbin "baserom.gba", 0xEAB325, 0x89C
    .global gDataPtr_08EABBC1
gDataPtr_08EABBC1:
    .incbin "baserom.gba", 0xEABBC1, 0x6C1
    .global gDataPtr_08EAC282
gDataPtr_08EAC282:
    .incbin "baserom.gba", 0xEAC282, 0x5E2
    .global gDataPtr_08EAC864
gDataPtr_08EAC864:
    .4byte gDataPtr_08EA6A04
    .4byte gDataPtr_08EAC870
    .4byte gDataPtr_08EAC87C
    .global gDataPtr_08EAC870
gDataPtr_08EAC870:
    .4byte gDataPtr_08EA6A39
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EAC87C
gDataPtr_08EAC87C:
    .4byte gDataPtr_08EA6A40
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EAC888
gDataPtr_08EAC888:
    .4byte gDataPtr_08EA6A47
    .4byte gDataPtr_08EAC894
    .4byte gDataPtr_08EAC8A0
    .global gDataPtr_08EAC894
gDataPtr_08EAC894:
    .4byte gDataPtr_08EA6A4B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EAC8A0
gDataPtr_08EAC8A0:
    .4byte gDataPtr_08EA6B1B
    .4byte gDataPtr_08EAC8AC
    .4byte gDataPtr_08EAC8B8
    .global gDataPtr_08EAC8AC
gDataPtr_08EAC8AC:
    .4byte gDataPtr_08EA6B1F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EAC8B8
gDataPtr_08EAC8B8:
    .4byte gDataPtr_08EA6C41
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EAC8C4
gDataPtr_08EAC8C4:
    .4byte gDataPtr_08EA6D9F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EAC8D0
gDataPtr_08EAC8D0:
    .4byte gDataPtr_08EA6EE2
    .4byte gDataPtr_08EAC8DC
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EAC8DC
gDataPtr_08EAC8DC:
    .4byte gDataPtr_08EA7702
    .4byte gDataPtr_08EAC8E8
    .4byte gNullScript
    .global gDataPtr_08EAC8E8
gDataPtr_08EAC8E8:
    .4byte gDataPtr_08EA7A06
    .4byte gDataPtr_08EAC8F4
    .4byte gDataPtr_08EAC900
    .global gDataPtr_08EAC8F4
gDataPtr_08EAC8F4:
    .4byte gDataPtr_08EA7E13
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EAC900
gDataPtr_08EAC900:
    .4byte gDataPtr_08EA7EE2
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EAC90C
gDataPtr_08EAC90C:
    .4byte gDataPtr_08EA7FD4
    .4byte gDataPtr_08EAC918
    .4byte gDataPtr_08EAC924
    .global gDataPtr_08EAC918
gDataPtr_08EAC918:
    .4byte gDataPtr_08EA7FD8
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EAC924
gDataPtr_08EAC924:
    .4byte gDataPtr_08EA855F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EAC930
gDataPtr_08EAC930:
    .4byte gDataPtr_08EA8735
    .4byte gDataPtr_08EAC93C
    .4byte gDataPtr_08EAC954
    .global gDataPtr_08EAC93C
gDataPtr_08EAC93C:
    .4byte gDataPtr_08EA8739
    .4byte gDataPtr_08EAC948
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EAC948
gDataPtr_08EAC948:
    .4byte gDataPtr_08EA8B29
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EAC954
gDataPtr_08EAC954:
    .4byte gDataPtr_08EA9262
    .4byte gDataPtr_08EAC960
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EAC960
gDataPtr_08EAC960:
    .4byte gDataPtr_08EA9555
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EAC96C
gDataPtr_08EAC96C:
    .4byte gDataPtr_08EA96E2
    .4byte gDataPtr_08EAC978
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EAC978
gDataPtr_08EAC978:
    .4byte gDataPtr_08EAAA4D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EAC984
gDataPtr_08EAC984:
    .4byte gDataPtr_08EAAFAF
    .4byte gDataPtr_08EAC9A8
    .4byte gDataPtr_08EAC990
    .global gDataPtr_08EAC990
gDataPtr_08EAC990:
    .4byte gDataPtr_08EAB0DD
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EAC99C
gDataPtr_08EAC99C:
    .4byte gDataPtr_08EAB162
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EAC9A8
gDataPtr_08EAC9A8:
    .4byte gDataPtr_08EAB31D
    .4byte gDataPtr_08EAC9C0
    .4byte gDataPtr_08EAC9B4
    .global gDataPtr_08EAC9B4
gDataPtr_08EAC9B4:
    .4byte gDataPtr_08EAB321
    .4byte gDataPtr_08EAC9CC
    .4byte gDataPtr_08EAC9D8
    .global gDataPtr_08EAC9C0
gDataPtr_08EAC9C0:
    .4byte gDataPtr_08EAB325
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EAC9CC
gDataPtr_08EAC9CC:
    .4byte gDataPtr_08EABBC1
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EAC9D8
gDataPtr_08EAC9D8:
    .4byte gDataPtr_08EAC282
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EAC9E4
gDataPtr_08EAC9E4:
    .incbin "baserom.gba", 0xEAC9E4, 0x4
    .global gDataPtr_08EAC9E8
gDataPtr_08EAC9E8:
    .incbin "baserom.gba", 0xEAC9E8, 0x4
    .global gDataPtr_08EAC9EC
gDataPtr_08EAC9EC:
    .incbin "baserom.gba", 0xEAC9EC, 0x263
    .global gDataPtr_08EACC4F
gDataPtr_08EACC4F:
    .incbin "baserom.gba", 0xEACC4F, 0xC6
    .global gDataPtr_08EACD15
gDataPtr_08EACD15:
    .incbin "baserom.gba", 0xEACD15, 0x59F
    .global gDataPtr_08EAD2B4
gDataPtr_08EAD2B4:
    .incbin "baserom.gba", 0xEAD2B4, 0x2F4
    .global gDataPtr_08EAD5A8
gDataPtr_08EAD5A8:
    .incbin "baserom.gba", 0xEAD5A8, 0x258
    .global gDataPtr_08EAD800
gDataPtr_08EAD800:
    .incbin "baserom.gba", 0xEAD800, 0x1EC
    .global gDataPtr_08EAD9EC
gDataPtr_08EAD9EC:
    .4byte gDataPtr_08EAC9E4
    .4byte gDataPtr_08EADA04
    .4byte gDataPtr_08EADA34
    .global gDataPtr_08EAD9F8
gDataPtr_08EAD9F8:
    .4byte gDataPtr_08EAC9E8
    .4byte gDataPtr_08EADA04
    .4byte gDataPtr_08EADA40
    .global gDataPtr_08EADA04
gDataPtr_08EADA04:
    .4byte gDataPtr_08EAC9EC
    .4byte gDataPtr_08EADA10
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EADA10
gDataPtr_08EADA10:
    .4byte gDataPtr_08EACC4F
    .4byte gDataPtr_08EADA1C
    .4byte gNullScript
    .global gDataPtr_08EADA1C
gDataPtr_08EADA1C:
    .4byte gDataPtr_08EACD15
    .4byte gDataPtr_08EADA28
    .4byte gNullScript
    .global gDataPtr_08EADA28
gDataPtr_08EADA28:
    .4byte gDataPtr_08EAD2B4
    .4byte gDataPtr_08F04250
    .4byte gNullScript
    .global gDataPtr_08EADA34
gDataPtr_08EADA34:
    .4byte gDataPtr_08EAD5A8
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EADA40
gDataPtr_08EADA40:
    .4byte gDataPtr_08EAD800
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EADA4C
gDataPtr_08EADA4C:
    .incbin "baserom.gba", 0xEADA4C, 0x2CE
    .global gDataPtr_08EADD1A
gDataPtr_08EADD1A:
    .incbin "baserom.gba", 0xEADD1A, 0x4
    .global gDataPtr_08EADD1E
gDataPtr_08EADD1E:
    .incbin "baserom.gba", 0xEADD1E, 0x4
    .global gDataPtr_08EADD22
gDataPtr_08EADD22:
    .incbin "baserom.gba", 0xEADD22, 0x274
    .global gDataPtr_08EADF96
gDataPtr_08EADF96:
    .incbin "baserom.gba", 0xEADF96, 0x109
    .global gDataPtr_08EAE09F
gDataPtr_08EAE09F:
    .incbin "baserom.gba", 0xEAE09F, 0x4
    .global gDataPtr_08EAE0A3
gDataPtr_08EAE0A3:
    .incbin "baserom.gba", 0xEAE0A3, 0x1E9
    .global gDataPtr_08EAE28C
gDataPtr_08EAE28C:
    .incbin "baserom.gba", 0xEAE28C, 0x248
    .global gDataPtr_08EAE4D4
gDataPtr_08EAE4D4:
    .incbin "baserom.gba", 0xEAE4D4, 0xDC
    .global gDataPtr_08EAE5B0
gDataPtr_08EAE5B0:
    .incbin "baserom.gba", 0xEAE5B0, 0x288
    .global gDataPtr_08EAE838
gDataPtr_08EAE838:
    .incbin "baserom.gba", 0xEAE838, 0x3F1
    .global gDataPtr_08EAEC29
gDataPtr_08EAEC29:
    .incbin "baserom.gba", 0xEAEC29, 0x60B
    .global gDataPtr_08EAF234
gDataPtr_08EAF234:
    .incbin "baserom.gba", 0xEAF234, 0x828
    .global gDataPtr_08EAFA5C
gDataPtr_08EAFA5C:
    .incbin "baserom.gba", 0xEAFA5C, 0x3C
    .global gDataPtr_08EAFA98
gDataPtr_08EAFA98:
    .incbin "baserom.gba", 0xEAFA98, 0x36
    .global gDataPtr_08EAFACE
gDataPtr_08EAFACE:
    .incbin "baserom.gba", 0xEAFACE, 0x176
    .global gDataPtr_08EAFC44
gDataPtr_08EAFC44:
    .incbin "baserom.gba", 0xEAFC44, 0x3FC
    .global gDataPtr_08EB0040
gDataPtr_08EB0040:
    .incbin "baserom.gba", 0xEB0040, 0x1A
    .global gDataPtr_08EB005A
gDataPtr_08EB005A:
    .incbin "baserom.gba", 0xEB005A, 0x692
    .global gDataPtr_08EB06EC
gDataPtr_08EB06EC:
    .incbin "baserom.gba", 0xEB06EC, 0x176
    .global gDataPtr_08EB0862
gDataPtr_08EB0862:
    .incbin "baserom.gba", 0xEB0862, 0x3FC
    .global gDataPtr_08EB0C5E
gDataPtr_08EB0C5E:
    .incbin "baserom.gba", 0xEB0C5E, 0x1A
    .global gDataPtr_08EB0C78
gDataPtr_08EB0C78:
    .incbin "baserom.gba", 0xEB0C78, 0x692
    .global gDataPtr_08EB130A
gDataPtr_08EB130A:
    .incbin "baserom.gba", 0xEB130A, 0x1F
    .global gDataPtr_08EB1329
gDataPtr_08EB1329:
    .incbin "baserom.gba", 0xEB1329, 0x388
    .global gDataPtr_08EB16B1
gDataPtr_08EB16B1:
    .incbin "baserom.gba", 0xEB16B1, 0x32E
    .global gDataPtr_08EB19DF
gDataPtr_08EB19DF:
    .incbin "baserom.gba", 0xEB19DF, 0x341
    .global gDataPtr_08EB1D20
gDataPtr_08EB1D20:
    .incbin "baserom.gba", 0xEB1D20, 0x14
    .global gDataPtr_08EB1D34
gDataPtr_08EB1D34:
    .incbin "baserom.gba", 0xEB1D34, 0x119C
    .global gDataPtr_08EB2ED0
gDataPtr_08EB2ED0:
    .incbin "baserom.gba", 0xEB2ED0, 0x1D7
    .global gDataPtr_08EB30A7
gDataPtr_08EB30A7:
    .incbin "baserom.gba", 0xEB30A7, 0xAAD
    .global gDataPtr_08EB3B54
gDataPtr_08EB3B54:
    .incbin "baserom.gba", 0xEB3B54, 0x7F
    .global gDataPtr_08EB3BD3
gDataPtr_08EB3BD3:
    .incbin "baserom.gba", 0xEB3BD3, 0x685
    .global gDataPtr_08EB4258
gDataPtr_08EB4258:
    .4byte gDataPtr_08EADA4C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EB4264
gDataPtr_08EB4264:
    .4byte gDataPtr_08EADD1A
    .4byte gDataPtr_08EB427C
    .4byte gDataPtr_08EB4288
    .global gDataPtr_08EB4270
gDataPtr_08EB4270:
    .4byte gDataPtr_08EADD1E
    .4byte gDataPtr_08EB427C
    .4byte gDataPtr_08EB4294
    .global gDataPtr_08EB427C
gDataPtr_08EB427C:
    .4byte gDataPtr_08EADD22
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EB4288
gDataPtr_08EB4288:
    .4byte gDataPtr_08EADF96
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EB4294
gDataPtr_08EB4294:
    .4byte gDataPtr_08EAE09F
    .4byte gDataPtr_08EB42A0
    .4byte gDataPtr_08EB42D0
    .global gDataPtr_08EB42A0
gDataPtr_08EB42A0:
    .4byte gDataPtr_08EAE0A3
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EB42AC
gDataPtr_08EB42AC:
    .4byte gDataPtr_08EAE28C
    .4byte gDataPtr_08EB42B8
    .4byte gDataPtr_08EB42C4
    .global gDataPtr_08EB42B8
gDataPtr_08EB42B8:
    .4byte gDataPtr_08EAE4D4
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EB42C4
gDataPtr_08EB42C4:
    .4byte gDataPtr_08EAE5B0
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EB42D0
gDataPtr_08EB42D0:
    .4byte gDataPtr_08EAE838
    .4byte gDataPtr_08EB42DC
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EB42DC
gDataPtr_08EB42DC:
    .4byte gDataPtr_08EAEC29
    .4byte gDataPtr_08EB42E8
    .4byte gNullScript
    .global gDataPtr_08EB42E8
gDataPtr_08EB42E8:
    .4byte gDataPtr_08EAF234
    .4byte gDataPtr_08EB42F4
    .4byte gDataPtr_08EB4300
    .global gDataPtr_08EB42F4
gDataPtr_08EB42F4:
    .4byte gDataPtr_08EAFA5C
    .4byte gDataPtr_08EB430C
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EB4300
gDataPtr_08EB4300:
    .4byte gDataPtr_08EAFA98
    .4byte gDataPtr_08EB433C
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EB430C
gDataPtr_08EB430C:
    .4byte gDataPtr_08EAFACE
    .4byte gDataPtr_08EB4318
    .4byte gNullScript
    .global gDataPtr_08EB4318
gDataPtr_08EB4318:
    .4byte gDataPtr_08EAFC44
    .4byte gDataPtr_08EB4324
    .4byte gNullScript
    .global gDataPtr_08EB4324
gDataPtr_08EB4324:
    .4byte gDataPtr_08EB0040
    .4byte gDataPtr_08EB4330
    .4byte gNullScript
    .global gDataPtr_08EB4330
gDataPtr_08EB4330:
    .4byte gDataPtr_08EB005A
    .4byte gDataPtr_08EB436C
    .4byte gNullScript
    .global gDataPtr_08EB433C
gDataPtr_08EB433C:
    .4byte gDataPtr_08EB06EC
    .4byte gDataPtr_08EB4348
    .4byte gNullScript
    .global gDataPtr_08EB4348
gDataPtr_08EB4348:
    .4byte gDataPtr_08EB0862
    .4byte gDataPtr_08EB4354
    .4byte gNullScript
    .global gDataPtr_08EB4354
gDataPtr_08EB4354:
    .4byte gDataPtr_08EB0C5E
    .4byte gDataPtr_08EB4360
    .4byte gNullScript
    .global gDataPtr_08EB4360
gDataPtr_08EB4360:
    .4byte gDataPtr_08EB0C78
    .4byte gDataPtr_08EB436C
    .4byte gNullScript
    .global gDataPtr_08EB436C
gDataPtr_08EB436C:
    .4byte gDataPtr_08EB130A
    .4byte gDataPtr_08EB4378
    .4byte gNullScript
    .global gDataPtr_08EB4378
gDataPtr_08EB4378:
    .4byte gDataPtr_08EB1329
    .4byte gDataPtr_08EB4384
    .4byte gDataPtr_08EB4390
    .global gDataPtr_08EB4384
gDataPtr_08EB4384:
    .4byte gDataPtr_08EB16B1
    .4byte gDataPtr_08EB439C
    .4byte gNullScript
    .global gDataPtr_08EB4390
gDataPtr_08EB4390:
    .4byte gDataPtr_08EB19DF
    .4byte gDataPtr_08EB439C
    .4byte gNullScript
    .global gDataPtr_08EB439C
gDataPtr_08EB439C:
    .4byte gDataPtr_08EB1D20
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EB43A8
gDataPtr_08EB43A8:
    .4byte gDataPtr_08EB1D34
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EB43B4
gDataPtr_08EB43B4:
    .4byte gDataPtr_08EB2ED0
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EB43C0
gDataPtr_08EB43C0:
    .4byte gDataPtr_08EB30A7
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EB43CC
gDataPtr_08EB43CC:
    .4byte gDataPtr_08EB3B54
    .4byte gDataPtr_08EB43D8
    .4byte gNullScript
    .global gDataPtr_08EB43D8
gDataPtr_08EB43D8:
    .4byte gDataPtr_08EB3BD3
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EB43E4
gDataPtr_08EB43E4:
    .incbin "baserom.gba", 0xEB43E4, 0x4
    .global gDataPtr_08EB43E8
gDataPtr_08EB43E8:
    .incbin "baserom.gba", 0xEB43E8, 0x4
    .global gDataPtr_08EB43EC
gDataPtr_08EB43EC:
    .incbin "baserom.gba", 0xEB43EC, 0x1CB
    .global gDataPtr_08EB45B7
gDataPtr_08EB45B7:
    .incbin "baserom.gba", 0xEB45B7, 0x4
    .global gDataPtr_08EB45BB
gDataPtr_08EB45BB:
    .incbin "baserom.gba", 0xEB45BB, 0xBA
    .global gDataPtr_08EB4675
gDataPtr_08EB4675:
    .incbin "baserom.gba", 0xEB4675, 0x3E9
    .global gDataPtr_08EB4A5E
gDataPtr_08EB4A5E:
    .incbin "baserom.gba", 0xEB4A5E, 0x899
    .global gDataPtr_08EB52F7
gDataPtr_08EB52F7:
    .incbin "baserom.gba", 0xEB52F7, 0x815
    .global gDataPtr_08EB5B0C
gDataPtr_08EB5B0C:
    .incbin "baserom.gba", 0xEB5B0C, 0x2B
    .global gDataPtr_08EB5B37
gDataPtr_08EB5B37:
    .incbin "baserom.gba", 0xEB5B37, 0x27
    .global gDataPtr_08EB5B5E
gDataPtr_08EB5B5E:
    .incbin "baserom.gba", 0xEB5B5E, 0x82
    .global gDataPtr_08EB5BE0
gDataPtr_08EB5BE0:
    .incbin "baserom.gba", 0xEB5BE0, 0x3E7
    .global gDataPtr_08EB5FC7
gDataPtr_08EB5FC7:
    .incbin "baserom.gba", 0xEB5FC7, 0x13
    .global gDataPtr_08EB5FDA
gDataPtr_08EB5FDA:
    .incbin "baserom.gba", 0xEB5FDA, 0x699
    .global gDataPtr_08EB6673
gDataPtr_08EB6673:
    .incbin "baserom.gba", 0xEB6673, 0x82
    .global gDataPtr_08EB66F5
gDataPtr_08EB66F5:
    .incbin "baserom.gba", 0xEB66F5, 0x3E7
    .global gDataPtr_08EB6ADC
gDataPtr_08EB6ADC:
    .incbin "baserom.gba", 0xEB6ADC, 0x13
    .global gDataPtr_08EB6AEF
gDataPtr_08EB6AEF:
    .incbin "baserom.gba", 0xEB6AEF, 0x699
    .global gDataPtr_08EB7188
gDataPtr_08EB7188:
    .incbin "baserom.gba", 0xEB7188, 0x13
    .global gDataPtr_08EB719B
gDataPtr_08EB719B:
    .incbin "baserom.gba", 0xEB719B, 0x371
    .global gDataPtr_08EB750C
gDataPtr_08EB750C:
    .incbin "baserom.gba", 0xEB750C, 0x32E
    .global gDataPtr_08EB783A
gDataPtr_08EB783A:
    .incbin "baserom.gba", 0xEB783A, 0x341
    .global gDataPtr_08EB7B7B
gDataPtr_08EB7B7B:
    .incbin "baserom.gba", 0xEB7B7B, 0xD
    .global gDataPtr_08EB7B88
gDataPtr_08EB7B88:
    .incbin "baserom.gba", 0xEB7B88, 0x113
    .global gDataPtr_08EB7C9B
gDataPtr_08EB7C9B:
    .incbin "baserom.gba", 0xEB7C9B, 0x245
    .global gDataPtr_08EB7EE0
gDataPtr_08EB7EE0:
    .incbin "baserom.gba", 0xEB7EE0, 0x25A
    .global gDataPtr_08EB813A
gDataPtr_08EB813A:
    .incbin "baserom.gba", 0xEB813A, 0x113
    .global gDataPtr_08EB824D
gDataPtr_08EB824D:
    .incbin "baserom.gba", 0xEB824D, 0x276
    .global gDataPtr_08EB84C3
gDataPtr_08EB84C3:
    .incbin "baserom.gba", 0xEB84C3, 0x113
    .global gDataPtr_08EB85D6
gDataPtr_08EB85D6:
    .incbin "baserom.gba", 0xEB85D6, 0x29B
    .global gDataPtr_08EB8871
gDataPtr_08EB8871:
    .incbin "baserom.gba", 0xEB8871, 0x113
    .global gDataPtr_08EB8984
gDataPtr_08EB8984:
    .incbin "baserom.gba", 0xEB8984, 0x27F
    .global gDataPtr_08EB8C03
gDataPtr_08EB8C03:
    .incbin "baserom.gba", 0xEB8C03, 0x113
    .global gDataPtr_08EB8D16
gDataPtr_08EB8D16:
    .incbin "baserom.gba", 0xEB8D16, 0x28B
    .global gDataPtr_08EB8FA1
gDataPtr_08EB8FA1:
    .incbin "baserom.gba", 0xEB8FA1, 0x10
    .global gDataPtr_08EB8FB1
gDataPtr_08EB8FB1:
    .incbin "baserom.gba", 0xEB8FB1, 0x13
    .global gDataPtr_08EB8FC4
gDataPtr_08EB8FC4:
    .4byte gDataPtr_08EB43E4
    .4byte gDataPtr_08EB8FDC
    .4byte gDataPtr_08EB8FDC
    .global gDataPtr_08EB8FD0
gDataPtr_08EB8FD0:
    .4byte gDataPtr_08EB43E8
    .4byte gDataPtr_08EB8FDC
    .4byte gDataPtr_08EB8FE8
    .global gDataPtr_08EB8FDC
gDataPtr_08EB8FDC:
    .4byte gDataPtr_08EB43EC
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EB8FE8
gDataPtr_08EB8FE8:
    .4byte gDataPtr_08EB45B7
    .4byte gDataPtr_08EB8FF4
    .4byte gDataPtr_08EB8FF4
    .global gDataPtr_08EB8FF4
gDataPtr_08EB8FF4:
    .4byte gDataPtr_08EB45BB
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EB9000
gDataPtr_08EB9000:
    .4byte gDataPtr_08EB4675
    .4byte gDataPtr_08EB900C
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EB900C
gDataPtr_08EB900C:
    .4byte gDataPtr_08EB4A5E
    .4byte gDataPtr_08EB9018
    .4byte gNullScript
    .global gDataPtr_08EB9018
gDataPtr_08EB9018:
    .4byte gDataPtr_08EB52F7
    .4byte gDataPtr_08EB9024
    .4byte gDataPtr_08EB9030
    .global gDataPtr_08EB9024
gDataPtr_08EB9024:
    .4byte gDataPtr_08EB5B0C
    .4byte gDataPtr_08EB903C
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EB9030
gDataPtr_08EB9030:
    .4byte gDataPtr_08EB5B37
    .4byte gDataPtr_08EB906C
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EB903C
gDataPtr_08EB903C:
    .4byte gDataPtr_08EB5B5E
    .4byte gDataPtr_08EB9048
    .4byte gNullScript
    .global gDataPtr_08EB9048
gDataPtr_08EB9048:
    .4byte gDataPtr_08EB5BE0
    .4byte gDataPtr_08EB9054
    .4byte gNullScript
    .global gDataPtr_08EB9054
gDataPtr_08EB9054:
    .4byte gDataPtr_08EB5FC7
    .4byte gDataPtr_08EB9060
    .4byte gNullScript
    .global gDataPtr_08EB9060
gDataPtr_08EB9060:
    .4byte gDataPtr_08EB5FDA
    .4byte gDataPtr_08EB909C
    .4byte gNullScript
    .global gDataPtr_08EB906C
gDataPtr_08EB906C:
    .4byte gDataPtr_08EB6673
    .4byte gDataPtr_08EB9078
    .4byte gNullScript
    .global gDataPtr_08EB9078
gDataPtr_08EB9078:
    .4byte gDataPtr_08EB66F5
    .4byte gDataPtr_08EB9084
    .4byte gNullScript
    .global gDataPtr_08EB9084
gDataPtr_08EB9084:
    .4byte gDataPtr_08EB6ADC
    .4byte gDataPtr_08EB9090
    .4byte gNullScript
    .global gDataPtr_08EB9090
gDataPtr_08EB9090:
    .4byte gDataPtr_08EB6AEF
    .4byte gDataPtr_08EB909C
    .4byte gNullScript
    .global gDataPtr_08EB909C
gDataPtr_08EB909C:
    .4byte gDataPtr_08EB7188
    .4byte gDataPtr_08EB90A8
    .4byte gNullScript
    .global gDataPtr_08EB90A8
gDataPtr_08EB90A8:
    .4byte gDataPtr_08EB719B
    .4byte gDataPtr_08EB90B4
    .4byte gDataPtr_08EB90C0
    .global gDataPtr_08EB90B4
gDataPtr_08EB90B4:
    .4byte gDataPtr_08EB750C
    .4byte gDataPtr_08EB90CC
    .4byte gNullScript
    .global gDataPtr_08EB90C0
gDataPtr_08EB90C0:
    .4byte gDataPtr_08EB783A
    .4byte gDataPtr_08EB90CC
    .4byte gNullScript
    .global gDataPtr_08EB90CC
gDataPtr_08EB90CC:
    .4byte gDataPtr_08EB7B7B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EB90D8
gDataPtr_08EB90D8:
    .4byte gDataPtr_08EB7B88
    .4byte gDataPtr_08EB90E4
    .4byte gDataPtr_08EB9168
    .global gDataPtr_08EB90E4
gDataPtr_08EB90E4:
    .4byte gDataPtr_08EB7C9B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EB90F0
gDataPtr_08EB90F0:
    .4byte gDataPtr_08EB7EE0
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EB90FC
gDataPtr_08EB90FC:
    .4byte gDataPtr_08EB813A
    .4byte gDataPtr_08EB9108
    .4byte gDataPtr_08EB9168
    .global gDataPtr_08EB9108
gDataPtr_08EB9108:
    .4byte gDataPtr_08EB824D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EB9114
gDataPtr_08EB9114:
    .4byte gDataPtr_08EB84C3
    .4byte gDataPtr_08EB9120
    .4byte gDataPtr_08EB9168
    .global gDataPtr_08EB9120
gDataPtr_08EB9120:
    .4byte gDataPtr_08EB85D6
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EB912C
gDataPtr_08EB912C:
    .4byte gDataPtr_08EB8871
    .4byte gDataPtr_08EB9138
    .4byte gDataPtr_08EB9168
    .global gDataPtr_08EB9138
gDataPtr_08EB9138:
    .4byte gDataPtr_08EB8984
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EB9144
gDataPtr_08EB9144:
    .4byte gDataPtr_08EB8C03
    .4byte gDataPtr_08EB9150
    .4byte gDataPtr_08EB9168
    .global gDataPtr_08EB9150
gDataPtr_08EB9150:
    .4byte gDataPtr_08EB8D16
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EB915C
gDataPtr_08EB915C:
    .4byte gDataPtr_08EB8FA1
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EB9168
gDataPtr_08EB9168:
    .4byte gDataPtr_08EB8FB1
    .4byte gDataPtr_08F0404C
    .4byte gNullScript
    .global gDataPtr_08EB9174
gDataPtr_08EB9174:
    .incbin "baserom.gba", 0xEB9174, 0x4
    .global gDataPtr_08EB9178
gDataPtr_08EB9178:
    .incbin "baserom.gba", 0xEB9178, 0x4
    .global gDataPtr_08EB917C
gDataPtr_08EB917C:
    .incbin "baserom.gba", 0xEB917C, 0x280
    .global gDataPtr_08EB93FC
gDataPtr_08EB93FC:
    .incbin "baserom.gba", 0xEB93FC, 0x618
    .global gDataPtr_08EB9A14
gDataPtr_08EB9A14:
    .incbin "baserom.gba", 0xEB9A14, 0x233
    .global gDataPtr_08EB9C47
gDataPtr_08EB9C47:
    .incbin "baserom.gba", 0xEB9C47, 0x2A4
    .global gDataPtr_08EB9EEB
gDataPtr_08EB9EEB:
    .incbin "baserom.gba", 0xEB9EEB, 0x4EF
    .global gDataPtr_08EBA3DA
gDataPtr_08EBA3DA:
    .incbin "baserom.gba", 0xEBA3DA, 0x260
    .global gDataPtr_08EBA63A
gDataPtr_08EBA63A:
    .incbin "baserom.gba", 0xEBA63A, 0x1EC
    .global gDataPtr_08EBA826
gDataPtr_08EBA826:
    .incbin "baserom.gba", 0xEBA826, 0x33C
    .global gDataPtr_08EBAB62
gDataPtr_08EBAB62:
    .incbin "baserom.gba", 0xEBAB62, 0xDA
    .global gDataPtr_08EBAC3C
gDataPtr_08EBAC3C:
    .incbin "baserom.gba", 0xEBAC3C, 0x200
    .global gDataPtr_08EBAE3C
gDataPtr_08EBAE3C:
    .incbin "baserom.gba", 0xEBAE3C, 0x74D
    .global gDataPtr_08EBB589
gDataPtr_08EBB589:
    .incbin "baserom.gba", 0xEBB589, 0x43A
    .global gDataPtr_08EBB9C3
gDataPtr_08EBB9C3:
    .incbin "baserom.gba", 0xEBB9C3, 0x67
    .global gDataPtr_08EBBA2A
gDataPtr_08EBBA2A:
    .incbin "baserom.gba", 0xEBBA2A, 0x12E
    .global gDataPtr_08EBBB58
gDataPtr_08EBBB58:
    .incbin "baserom.gba", 0xEBBB58, 0x1CE
    .global gDataPtr_08EBBD26
gDataPtr_08EBBD26:
    .incbin "baserom.gba", 0xEBBD26, 0x132
    .global gDataPtr_08EBBE58
gDataPtr_08EBBE58:
    .incbin "baserom.gba", 0xEBBE58, 0x1CE
    .global gDataPtr_08EBC026
gDataPtr_08EBC026:
    .incbin "baserom.gba", 0xEBC026, 0x44D
    .global gDataPtr_08EBC473
gDataPtr_08EBC473:
    .incbin "baserom.gba", 0xEBC473, 0x427
    .global gDataPtr_08EBC89A
gDataPtr_08EBC89A:
    .incbin "baserom.gba", 0xEBC89A, 0xD8
    .global gDataPtr_08EBC972
gDataPtr_08EBC972:
    .incbin "baserom.gba", 0xEBC972, 0x104
    .global gDataPtr_08EBCA76
gDataPtr_08EBCA76:
    .incbin "baserom.gba", 0xEBCA76, 0x3B7
    .global gDataPtr_08EBCE2D
gDataPtr_08EBCE2D:
    .incbin "baserom.gba", 0xEBCE2D, 0xC7
    .global gDataPtr_08EBCEF4
gDataPtr_08EBCEF4:
    .incbin "baserom.gba", 0xEBCEF4, 0x164
    .global gDataPtr_08EBD058
gDataPtr_08EBD058:
    .incbin "baserom.gba", 0xEBD058, 0x208
    .global gDataPtr_08EBD260
gDataPtr_08EBD260:
    .incbin "baserom.gba", 0xEBD260, 0xBA
    .global gDataPtr_08EBD31A
gDataPtr_08EBD31A:
    .incbin "baserom.gba", 0xEBD31A, 0x2AE
    .global gDataPtr_08EBD5C8
gDataPtr_08EBD5C8:
    .incbin "baserom.gba", 0xEBD5C8, 0x7E8
    .global gDataPtr_08EBDDB0
gDataPtr_08EBDDB0:
    .incbin "baserom.gba", 0xEBDDB0, 0x10
    .global gDataPtr_08EBDDC0
gDataPtr_08EBDDC0:
    .incbin "baserom.gba", 0xEBDDC0, 0x14F
    .global gDataPtr_08EBDF0F
gDataPtr_08EBDF0F:
    .incbin "baserom.gba", 0xEBDF0F, 0xBB6
    .global gDataPtr_08EBEAC5
gDataPtr_08EBEAC5:
    .incbin "baserom.gba", 0xEBEAC5, 0x7
    .global gDataPtr_08EBEACC
gDataPtr_08EBEACC:
    .4byte gDataPtr_08EB9174
    .4byte gDataPtr_08EBEAE4
    .4byte gDataPtr_08EBEB20
    .global gDataPtr_08EBEAD8
gDataPtr_08EBEAD8:
    .4byte gDataPtr_08EB9178
    .4byte gDataPtr_08EBEAE4
    .4byte gDataPtr_08EBEB2C
    .global gDataPtr_08EBEAE4
gDataPtr_08EBEAE4:
    .4byte gDataPtr_08EB917C
    .4byte gDataPtr_08EBEAF0
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EBEAF0
gDataPtr_08EBEAF0:
    .4byte gDataPtr_08EB93FC
    .4byte gDataPtr_08EBEAFC
    .4byte gDataPtr_08EBEB08
    .global gDataPtr_08EBEAFC
gDataPtr_08EBEAFC:
    .4byte gDataPtr_08EB9A14
    .4byte gDataPtr_08EBEB14
    .4byte gNullScript
    .global gDataPtr_08EBEB08
gDataPtr_08EBEB08:
    .4byte gDataPtr_08EB9C47
    .4byte gDataPtr_08EBEB14
    .4byte gNullScript
    .global gDataPtr_08EBEB14
gDataPtr_08EBEB14:
    .4byte gDataPtr_08EB9EEB
    .4byte gDataPtr_08F04250
    .4byte gNullScript
    .global gDataPtr_08EBEB20
gDataPtr_08EBEB20:
    .4byte gDataPtr_08EBA3DA
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EBEB2C
gDataPtr_08EBEB2C:
    .4byte gDataPtr_08EBA63A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EBEB38
gDataPtr_08EBEB38:
    .4byte gDataPtr_08EBA826
    .4byte gDataPtr_08EBEB44
    .4byte gNullScript
    .global gDataPtr_08EBEB44
gDataPtr_08EBEB44:
    .4byte gDataPtr_08EBAB62
    .4byte gDataPtr_08EBEB50
    .4byte gDataPtr_08EBEB5C
    .global gDataPtr_08EBEB50
gDataPtr_08EBEB50:
    .4byte gDataPtr_08EBAC3C
    .4byte gDataPtr_08EBEB68
    .4byte gNullScript
    .global gDataPtr_08EBEB5C
gDataPtr_08EBEB5C:
    .4byte gDataPtr_08EBAE3C
    .4byte gDataPtr_08EBEB68
    .4byte gNullScript
    .global gDataPtr_08EBEB68
gDataPtr_08EBEB68:
    .4byte gDataPtr_08EBB589
    .4byte gDataPtr_08EBEB74
    .4byte gNullScript
    .global gDataPtr_08EBEB74
gDataPtr_08EBEB74:
    .4byte gDataPtr_08EBB9C3
    .4byte gDataPtr_08EBEB80
    .4byte gDataPtr_08EBEB98
    .global gDataPtr_08EBEB80
gDataPtr_08EBEB80:
    .4byte gDataPtr_08EBBA2A
    .4byte gDataPtr_08EBEB8C
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EBEB8C
gDataPtr_08EBEB8C:
    .4byte gDataPtr_08EBBB58
    .4byte gDataPtr_08EBEBB0
    .4byte gNullScript
    .global gDataPtr_08EBEB98
gDataPtr_08EBEB98:
    .4byte gDataPtr_08EBBD26
    .4byte gDataPtr_08EBEBA4
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EBEBA4
gDataPtr_08EBEBA4:
    .4byte gDataPtr_08EBBE58
    .4byte gDataPtr_08EBEBB0
    .4byte gNullScript
    .global gDataPtr_08EBEBB0
gDataPtr_08EBEBB0:
    .4byte gDataPtr_08EBC026
    .4byte gDataPtr_08EBEBBC
    .4byte gNullScript
    .global gDataPtr_08EBEBBC
gDataPtr_08EBEBBC:
    .4byte gDataPtr_08EBC473
    .4byte gDataPtr_08EBEBC8
    .4byte gDataPtr_08EBEBD4
    .global gDataPtr_08EBEBC8
gDataPtr_08EBEBC8:
    .4byte gDataPtr_08EBC89A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EBEBD4
gDataPtr_08EBEBD4:
    .4byte gDataPtr_08EBC972
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EBEBE0
gDataPtr_08EBEBE0:
    .4byte gDataPtr_08EBCA76
    .4byte gDataPtr_08EBEBEC
    .4byte gDataPtr_08EBEBF8
    .global gDataPtr_08EBEBEC
gDataPtr_08EBEBEC:
    .4byte gDataPtr_08EBCE2D
    .4byte gDataPtr_08EBEC04
    .4byte gNullScript
    .global gDataPtr_08EBEBF8
gDataPtr_08EBEBF8:
    .4byte gDataPtr_08EBCEF4
    .4byte gDataPtr_08EBEC04
    .4byte gNullScript
    .global gDataPtr_08EBEC04
gDataPtr_08EBEC04:
    .4byte gDataPtr_08EBD058
    .4byte gDataPtr_08EBEC10
    .4byte gDataPtr_08EBEC1C
    .global gDataPtr_08EBEC10
gDataPtr_08EBEC10:
    .4byte gDataPtr_08EBD260
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EBEC1C
gDataPtr_08EBEC1C:
    .4byte gDataPtr_08EBD31A
    .4byte gDataPtr_08EBEC28
    .4byte gDataPtr_08EBEC40
    .global gDataPtr_08EBEC28
gDataPtr_08EBEC28:
    .4byte gDataPtr_08EBD5C8
    .4byte gDataPtr_08EBEC4C
    .4byte gDataPtr_08EBEC34
    .global gDataPtr_08EBEC34
gDataPtr_08EBEC34:
    .4byte gDataPtr_08EBDDB0
    .4byte gDataPtr_08F0404C
    .4byte gNullScript
    .global gDataPtr_08EBEC40
gDataPtr_08EBEC40:
    .4byte gDataPtr_08EBDDC0
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EBEC4C
gDataPtr_08EBEC4C:
    .4byte gDataPtr_08EBDF0F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EBEC58
gDataPtr_08EBEC58:
    .4byte gDataPtr_08EBEAC5
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EBEC64
gDataPtr_08EBEC64:
    .incbin "baserom.gba", 0xEBEC64, 0x4
    .global gDataPtr_08EBEC68
gDataPtr_08EBEC68:
    .incbin "baserom.gba", 0xEBEC68, 0xC
    .global gDataPtr_08EBEC74
gDataPtr_08EBEC74:
    .incbin "baserom.gba", 0xEBEC74, 0x140
    .global gDataPtr_08EBEDB4
gDataPtr_08EBEDB4:
    .incbin "baserom.gba", 0xEBEDB4, 0x4
    .global gDataPtr_08EBEDB8
gDataPtr_08EBEDB8:
    .incbin "baserom.gba", 0xEBEDB8, 0x1DA
    .global gDataPtr_08EBEF92
gDataPtr_08EBEF92:
    .incbin "baserom.gba", 0xEBEF92, 0x96
    .global gDataPtr_08EBF028
gDataPtr_08EBF028:
    .incbin "baserom.gba", 0xEBF028, 0x13D
    .global gDataPtr_08EBF165
gDataPtr_08EBF165:
    .incbin "baserom.gba", 0xEBF165, 0x4
    .global gDataPtr_08EBF169
gDataPtr_08EBF169:
    .incbin "baserom.gba", 0xEBF169, 0xDD
    .global gDataPtr_08EBF246
gDataPtr_08EBF246:
    .incbin "baserom.gba", 0xEBF246, 0x25A
    .global gDataPtr_08EBF4A0
gDataPtr_08EBF4A0:
    .incbin "baserom.gba", 0xEBF4A0, 0x31F
    .global gDataPtr_08EBF7BF
gDataPtr_08EBF7BF:
    .incbin "baserom.gba", 0xEBF7BF, 0x203
    .global gDataPtr_08EBF9C2
gDataPtr_08EBF9C2:
    .incbin "baserom.gba", 0xEBF9C2, 0x1DB
    .global gDataPtr_08EBFB9D
gDataPtr_08EBFB9D:
    .incbin "baserom.gba", 0xEBFB9D, 0x12C
    .global gDataPtr_08EBFCC9
gDataPtr_08EBFCC9:
    .incbin "baserom.gba", 0xEBFCC9, 0x168
    .global gDataPtr_08EBFE31
gDataPtr_08EBFE31:
    .incbin "baserom.gba", 0xEBFE31, 0x4
    .global gDataPtr_08EBFE35
gDataPtr_08EBFE35:
    .incbin "baserom.gba", 0xEBFE35, 0x37B
    .global gDataPtr_08EC01B0
gDataPtr_08EC01B0:
    .incbin "baserom.gba", 0xEC01B0, 0x10B
    .global gDataPtr_08EC02BB
gDataPtr_08EC02BB:
    .incbin "baserom.gba", 0xEC02BB, 0x14B
    .global gDataPtr_08EC0406
gDataPtr_08EC0406:
    .incbin "baserom.gba", 0xEC0406, 0x3B2
    .global gDataPtr_08EC07B8
gDataPtr_08EC07B8:
    .incbin "baserom.gba", 0xEC07B8, 0xE5
    .global gDataPtr_08EC089D
gDataPtr_08EC089D:
    .incbin "baserom.gba", 0xEC089D, 0xDF
    .global gDataPtr_08EC097C
gDataPtr_08EC097C:
    .incbin "baserom.gba", 0xEC097C, 0x11E
    .global gDataPtr_08EC0A9A
gDataPtr_08EC0A9A:
    .incbin "baserom.gba", 0xEC0A9A, 0x10E
    .global gDataPtr_08EC0BA8
gDataPtr_08EC0BA8:
    .incbin "baserom.gba", 0xEC0BA8, 0x11D
    .global gDataPtr_08EC0CC5
gDataPtr_08EC0CC5:
    .incbin "baserom.gba", 0xEC0CC5, 0x1B8
    .global gDataPtr_08EC0E7D
gDataPtr_08EC0E7D:
    .incbin "baserom.gba", 0xEC0E7D, 0x6BC
    .global gDataPtr_08EC1539
gDataPtr_08EC1539:
    .incbin "baserom.gba", 0xEC1539, 0x4
    .global gDataPtr_08EC153D
gDataPtr_08EC153D:
    .incbin "baserom.gba", 0xEC153D, 0x13C
    .global gDataPtr_08EC1679
gDataPtr_08EC1679:
    .incbin "baserom.gba", 0xEC1679, 0x180
    .global gDataPtr_08EC17F9
gDataPtr_08EC17F9:
    .incbin "baserom.gba", 0xEC17F9, 0xE7
    .global gDataPtr_08EC18E0
gDataPtr_08EC18E0:
    .incbin "baserom.gba", 0xEC18E0, 0x388
    .global gDataPtr_08EC1C68
gDataPtr_08EC1C68:
    .incbin "baserom.gba", 0xEC1C68, 0x168
    .global gDataPtr_08EC1DD0
gDataPtr_08EC1DD0:
    .incbin "baserom.gba", 0xEC1DD0, 0x1F7
    .global gDataPtr_08EC1FC7
gDataPtr_08EC1FC7:
    .incbin "baserom.gba", 0xEC1FC7, 0x1EE
    .global gDataPtr_08EC21B5
gDataPtr_08EC21B5:
    .incbin "baserom.gba", 0xEC21B5, 0x36F
    .global gDataPtr_08EC2524
gDataPtr_08EC2524:
    .4byte gDataPtr_08EBEC64
    .4byte gDataPtr_08EC2530
    .4byte gNullScript
    .global gDataPtr_08EC2530
gDataPtr_08EC2530:
    .4byte gDataPtr_08EBEC68
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC253C
gDataPtr_08EC253C:
    .4byte gDataPtr_08EBEC74
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC2548
gDataPtr_08EC2548:
    .4byte gDataPtr_08EBEDB4
    .4byte gDataPtr_08EC2554
    .4byte gDataPtr_08EC256C
    .global gDataPtr_08EC2554
gDataPtr_08EC2554:
    .4byte gDataPtr_08EBEDB8
    .4byte gDataPtr_08EC2560
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EC2560
gDataPtr_08EC2560:
    .4byte gDataPtr_08EBEF92
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC256C
gDataPtr_08EC256C:
    .4byte gDataPtr_08EBF028
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC2578
gDataPtr_08EC2578:
    .4byte gDataPtr_08EBF165
    .4byte gDataPtr_08EC2584
    .4byte gDataPtr_08EC25B4
    .global gDataPtr_08EC2584
gDataPtr_08EC2584:
    .4byte gDataPtr_08EBF169
    .4byte gDataPtr_08EC2590
    .4byte gDataPtr_08EC259C
    .global gDataPtr_08EC2590
gDataPtr_08EC2590:
    .4byte gDataPtr_08EBF246
    .4byte gDataPtr_08EC25A8
    .4byte gNullScript
    .global gDataPtr_08EC259C
gDataPtr_08EC259C:
    .4byte gDataPtr_08EBF4A0
    .4byte gDataPtr_08EC25A8
    .4byte gNullScript
    .global gDataPtr_08EC25A8
gDataPtr_08EC25A8:
    .4byte gDataPtr_08EBF7BF
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC25B4
gDataPtr_08EC25B4:
    .4byte gDataPtr_08EBF9C2
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC25C0
gDataPtr_08EC25C0:
    .4byte gDataPtr_08EBFB9D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC25CC
gDataPtr_08EC25CC:
    .4byte gDataPtr_08EBFCC9
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC25D8
gDataPtr_08EC25D8:
    .4byte gDataPtr_08EBFE31
    .4byte gDataPtr_08EC25E4
    .4byte gDataPtr_08EC25FC
    .global gDataPtr_08EC25E4
gDataPtr_08EC25E4:
    .4byte gDataPtr_08EBFE35
    .4byte gDataPtr_08EC25F0
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EC25F0
gDataPtr_08EC25F0:
    .4byte gDataPtr_08EC01B0
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC25FC
gDataPtr_08EC25FC:
    .4byte gDataPtr_08EC02BB
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC2608
gDataPtr_08EC2608:
    .4byte gDataPtr_08EC0406
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC2614
gDataPtr_08EC2614:
    .4byte gDataPtr_08EC07B8
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC2620
gDataPtr_08EC2620:
    .4byte gDataPtr_08EC089D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC262C
gDataPtr_08EC262C:
    .4byte gDataPtr_08EC097C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC2638
gDataPtr_08EC2638:
    .4byte gDataPtr_08EC0A9A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC2644
gDataPtr_08EC2644:
    .4byte gDataPtr_08EC0BA8
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC2650
gDataPtr_08EC2650:
    .4byte gDataPtr_08EC0CC5
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC265C
gDataPtr_08EC265C:
    .4byte gDataPtr_08EC0E7D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC2668
gDataPtr_08EC2668:
    .4byte gDataPtr_08EC1539
    .4byte gDataPtr_08EC2674
    .4byte gDataPtr_08EC268C
    .global gDataPtr_08EC2674
gDataPtr_08EC2674:
    .4byte gDataPtr_08EC153D
    .4byte gDataPtr_08EC2680
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EC2680
gDataPtr_08EC2680:
    .4byte gDataPtr_08EC1679
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC268C
gDataPtr_08EC268C:
    .4byte gDataPtr_08EC17F9
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC2698
gDataPtr_08EC2698:
    .4byte gDataPtr_08EC18E0
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC26A4
gDataPtr_08EC26A4:
    .4byte gDataPtr_08EC1C68
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC26B0
gDataPtr_08EC26B0:
    .4byte gDataPtr_08EC1DD0
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC26BC
gDataPtr_08EC26BC:
    .4byte gDataPtr_08EC1FC7
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC26C8
gDataPtr_08EC26C8:
    .4byte gDataPtr_08EC21B5
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC26D4
gDataPtr_08EC26D4:
    .incbin "baserom.gba", 0xEC26D4, 0x345
    .global gDataPtr_08EC2A19
gDataPtr_08EC2A19:
    .incbin "baserom.gba", 0xEC2A19, 0xD4
    .global gDataPtr_08EC2AED
gDataPtr_08EC2AED:
    .incbin "baserom.gba", 0xEC2AED, 0x1EB
    .global gDataPtr_08EC2CD8
gDataPtr_08EC2CD8:
    .incbin "baserom.gba", 0xEC2CD8, 0x4
    .global gDataPtr_08EC2CDC
gDataPtr_08EC2CDC:
    .incbin "baserom.gba", 0xEC2CDC, 0x4
    .global gDataPtr_08EC2CE0
gDataPtr_08EC2CE0:
    .incbin "baserom.gba", 0xEC2CE0, 0x4
    .global gDataPtr_08EC2CE4
gDataPtr_08EC2CE4:
    .incbin "baserom.gba", 0xEC2CE4, 0x5AE
    .global gDataPtr_08EC3292
gDataPtr_08EC3292:
    .incbin "baserom.gba", 0xEC3292, 0xC6
    .global gDataPtr_08EC3358
gDataPtr_08EC3358:
    .incbin "baserom.gba", 0xEC3358, 0x3A2
    .global gDataPtr_08EC36FA
gDataPtr_08EC36FA:
    .incbin "baserom.gba", 0xEC36FA, 0x430
    .global gDataPtr_08EC3B2A
gDataPtr_08EC3B2A:
    .incbin "baserom.gba", 0xEC3B2A, 0x2C8
    .global gDataPtr_08EC3DF2
gDataPtr_08EC3DF2:
    .incbin "baserom.gba", 0xEC3DF2, 0x123
    .global gDataPtr_08EC3F15
gDataPtr_08EC3F15:
    .incbin "baserom.gba", 0xEC3F15, 0x151
    .global gDataPtr_08EC4066
gDataPtr_08EC4066:
    .incbin "baserom.gba", 0xEC4066, 0x6D2
    .global gDataPtr_08EC4738
gDataPtr_08EC4738:
    .incbin "baserom.gba", 0xEC4738, 0xEF
    .global gDataPtr_08EC4827
gDataPtr_08EC4827:
    .incbin "baserom.gba", 0xEC4827, 0x1A
    .global gDataPtr_08EC4841
gDataPtr_08EC4841:
    .incbin "baserom.gba", 0xEC4841, 0xD0
    .global gDataPtr_08EC4911
gDataPtr_08EC4911:
    .incbin "baserom.gba", 0xEC4911, 0x1A
    .global gDataPtr_08EC492B
gDataPtr_08EC492B:
    .incbin "baserom.gba", 0xEC492B, 0xD0
    .global gDataPtr_08EC49FB
gDataPtr_08EC49FB:
    .incbin "baserom.gba", 0xEC49FB, 0x1A0
    .global gDataPtr_08EC4B9B
gDataPtr_08EC4B9B:
    .incbin "baserom.gba", 0xEC4B9B, 0x34E
    .global gDataPtr_08EC4EE9
gDataPtr_08EC4EE9:
    .incbin "baserom.gba", 0xEC4EE9, 0xE4
    .global gDataPtr_08EC4FCD
gDataPtr_08EC4FCD:
    .incbin "baserom.gba", 0xEC4FCD, 0xF8
    .global gDataPtr_08EC50C5
gDataPtr_08EC50C5:
    .incbin "baserom.gba", 0xEC50C5, 0xD6
    .global gDataPtr_08EC519B
gDataPtr_08EC519B:
    .incbin "baserom.gba", 0xEC519B, 0x173
    .global gDataPtr_08EC530E
gDataPtr_08EC530E:
    .incbin "baserom.gba", 0xEC530E, 0x5EB
    .global gDataPtr_08EC58F9
gDataPtr_08EC58F9:
    .incbin "baserom.gba", 0xEC58F9, 0x658
    .global gDataPtr_08EC5F51
gDataPtr_08EC5F51:
    .incbin "baserom.gba", 0xEC5F51, 0x357
    .global gDataPtr_08EC62A8
gDataPtr_08EC62A8:
    .4byte gDataPtr_08EC26D4
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC62B4
gDataPtr_08EC62B4:
    .4byte gDataPtr_08EC2A19
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC62C0
gDataPtr_08EC62C0:
    .4byte gDataPtr_08EC2AED
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC62CC
gDataPtr_08EC62CC:
    .4byte gDataPtr_08EC2CD8
    .4byte gDataPtr_08EC62D8
    .4byte gDataPtr_08EC632C
    .global gDataPtr_08EC62D8
gDataPtr_08EC62D8:
    .4byte gDataPtr_08EC2CDC
    .4byte gDataPtr_08EC62F0
    .4byte gDataPtr_08EC6320
    .global gDataPtr_08EC62E4
gDataPtr_08EC62E4:
    .4byte gDataPtr_08EC2CE0
    .4byte gDataPtr_08EC62F0
    .4byte gDataPtr_08EC6338
    .global gDataPtr_08EC62F0
gDataPtr_08EC62F0:
    .4byte gDataPtr_08EC2CE4
    .4byte gDataPtr_08EC62FC
    .4byte gDataPtr_08EC6308
    .global gDataPtr_08EC62FC
gDataPtr_08EC62FC:
    .4byte gDataPtr_08EC3292
    .4byte gDataPtr_08EC6314
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EC6308
gDataPtr_08EC6308:
    .4byte gDataPtr_08EC3358
    .4byte gDataPtr_08EC62FC
    .4byte gDataPtr_08EC6308
    .global gDataPtr_08EC6314
gDataPtr_08EC6314:
    .4byte gDataPtr_08EC36FA
    .4byte gDataPtr_08EC6320
    .4byte gNullScript
    .global gDataPtr_08EC6320
gDataPtr_08EC6320:
    .4byte gDataPtr_08EC3B2A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC632C
gDataPtr_08EC632C:
    .4byte gDataPtr_08EC3DF2
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC6338
gDataPtr_08EC6338:
    .4byte gDataPtr_08EC3F15
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC6344
gDataPtr_08EC6344:
    .4byte gDataPtr_08EC4066
    .4byte gDataPtr_08EC6350
    .4byte gNullScript
    .global gDataPtr_08EC6350
gDataPtr_08EC6350:
    .4byte gDataPtr_08EC4738
    .4byte gDataPtr_08EC635C
    .4byte gDataPtr_08EC6374
    .global gDataPtr_08EC635C
gDataPtr_08EC635C:
    .4byte gDataPtr_08EC4827
    .4byte gDataPtr_08EC6368
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EC6368
gDataPtr_08EC6368:
    .4byte gDataPtr_08EC4841
    .4byte gDataPtr_08EC638C
    .4byte gNullScript
    .global gDataPtr_08EC6374
gDataPtr_08EC6374:
    .4byte gDataPtr_08EC4911
    .4byte gDataPtr_08EC6380
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EC6380
gDataPtr_08EC6380:
    .4byte gDataPtr_08EC492B
    .4byte gDataPtr_08EC638C
    .4byte gNullScript
    .global gDataPtr_08EC638C
gDataPtr_08EC638C:
    .4byte gDataPtr_08EC49FB
    .4byte gDataPtr_08EC6398
    .4byte gNullScript
    .global gDataPtr_08EC6398
gDataPtr_08EC6398:
    .4byte gDataPtr_08EC4B9B
    .4byte gDataPtr_08EC63A4
    .4byte gDataPtr_08EC63B0
    .global gDataPtr_08EC63A4
gDataPtr_08EC63A4:
    .4byte gDataPtr_08EC4EE9
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC63B0
gDataPtr_08EC63B0:
    .4byte gDataPtr_08EC4FCD
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC63BC
gDataPtr_08EC63BC:
    .4byte gDataPtr_08EC50C5
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC63C8
gDataPtr_08EC63C8:
    .4byte gDataPtr_08EC519B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC63D4
gDataPtr_08EC63D4:
    .4byte gDataPtr_08EC530E
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC63E0
gDataPtr_08EC63E0:
    .4byte gDataPtr_08EC58F9
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC63EC
gDataPtr_08EC63EC:
    .4byte gDataPtr_08EC5F51
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC63F8
gDataPtr_08EC63F8:
    .incbin "baserom.gba", 0xEC63F8, 0x4
    .global gDataPtr_08EC63FC
gDataPtr_08EC63FC:
    .incbin "baserom.gba", 0xEC63FC, 0x4
    .global gDataPtr_08EC6400
gDataPtr_08EC6400:
    .incbin "baserom.gba", 0xEC6400, 0x28D
    .global gDataPtr_08EC668D
gDataPtr_08EC668D:
    .incbin "baserom.gba", 0xEC668D, 0x65F
    .global gDataPtr_08EC6CEC
gDataPtr_08EC6CEC:
    .incbin "baserom.gba", 0xEC6CEC, 0x269
    .global gDataPtr_08EC6F55
gDataPtr_08EC6F55:
    .incbin "baserom.gba", 0xEC6F55, 0x1F9
    .global gDataPtr_08EC714E
gDataPtr_08EC714E:
    .incbin "baserom.gba", 0xEC714E, 0x4
    .global gDataPtr_08EC7152
gDataPtr_08EC7152:
    .incbin "baserom.gba", 0xEC7152, 0x33B
    .global gDataPtr_08EC748D
gDataPtr_08EC748D:
    .incbin "baserom.gba", 0xEC748D, 0x305
    .global gDataPtr_08EC7792
gDataPtr_08EC7792:
    .incbin "baserom.gba", 0xEC7792, 0x4
    .global gDataPtr_08EC7796
gDataPtr_08EC7796:
    .incbin "baserom.gba", 0xEC7796, 0x52E
    .global gDataPtr_08EC7CC4
gDataPtr_08EC7CC4:
    .incbin "baserom.gba", 0xEC7CC4, 0xBA3
    .global gDataPtr_08EC8867
gDataPtr_08EC8867:
    .incbin "baserom.gba", 0xEC8867, 0x41B
    .global gDataPtr_08EC8C82
gDataPtr_08EC8C82:
    .incbin "baserom.gba", 0xEC8C82, 0x153
    .global gDataPtr_08EC8DD5
gDataPtr_08EC8DD5:
    .incbin "baserom.gba", 0xEC8DD5, 0xE37
    .global gDataPtr_08EC9C0C
gDataPtr_08EC9C0C:
    .4byte gDataPtr_08EC63F8
    .4byte gDataPtr_08EC9C24
    .4byte gDataPtr_08EC9C3C
    .global gDataPtr_08EC9C18
gDataPtr_08EC9C18:
    .4byte gDataPtr_08EC63FC
    .4byte gDataPtr_08EC9C24
    .4byte gDataPtr_08EC9C48
    .global gDataPtr_08EC9C24
gDataPtr_08EC9C24:
    .4byte gDataPtr_08EC6400
    .4byte gDataPtr_08EC9C30
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EC9C30
gDataPtr_08EC9C30:
    .4byte gDataPtr_08EC668D
    .4byte gDataPtr_08F04250
    .4byte gNullScript
    .global gDataPtr_08EC9C3C
gDataPtr_08EC9C3C:
    .4byte gDataPtr_08EC6CEC
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC9C48
gDataPtr_08EC9C48:
    .4byte gDataPtr_08EC6F55
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC9C54
gDataPtr_08EC9C54:
    .4byte gDataPtr_08EC714E
    .4byte gDataPtr_08EC9C60
    .4byte gDataPtr_08EC9C6C
    .global gDataPtr_08EC9C60
gDataPtr_08EC9C60:
    .4byte gDataPtr_08EC7152
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC9C6C
gDataPtr_08EC9C6C:
    .4byte gDataPtr_08EC748D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC9C78
gDataPtr_08EC9C78:
    .4byte gDataPtr_08EC7792
    .4byte gDataPtr_08EC9C84
    .4byte gDataPtr_08EC9C9C
    .global gDataPtr_08EC9C84
gDataPtr_08EC9C84:
    .4byte gDataPtr_08EC7796
    .4byte gDataPtr_08EC9C90
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EC9C90
gDataPtr_08EC9C90:
    .4byte gDataPtr_08EC7CC4
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC9C9C
gDataPtr_08EC9C9C:
    .4byte gDataPtr_08EC8867
    .4byte gDataPtr_08EC9CA8
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EC9CA8
gDataPtr_08EC9CA8:
    .4byte gDataPtr_08EC8C82
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC9CB4
gDataPtr_08EC9CB4:
    .4byte gDataPtr_08EC8DD5
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EC9CC0
gDataPtr_08EC9CC0:
    .incbin "baserom.gba", 0xEC9CC0, 0x177
    .global gDataPtr_08EC9E37
gDataPtr_08EC9E37:
    .incbin "baserom.gba", 0xEC9E37, 0x4
    .global gDataPtr_08EC9E3B
gDataPtr_08EC9E3B:
    .incbin "baserom.gba", 0xEC9E3B, 0x4
    .global gDataPtr_08EC9E3F
gDataPtr_08EC9E3F:
    .incbin "baserom.gba", 0xEC9E3F, 0x3D3
    .global gDataPtr_08ECA212
gDataPtr_08ECA212:
    .incbin "baserom.gba", 0xECA212, 0x422
    .global gDataPtr_08ECA634
gDataPtr_08ECA634:
    .incbin "baserom.gba", 0xECA634, 0x63E
    .global gDataPtr_08ECAC72
gDataPtr_08ECAC72:
    .incbin "baserom.gba", 0xECAC72, 0x1DB
    .global gDataPtr_08ECAE4D
gDataPtr_08ECAE4D:
    .incbin "baserom.gba", 0xECAE4D, 0x11E
    .global gDataPtr_08ECAF6B
gDataPtr_08ECAF6B:
    .incbin "baserom.gba", 0xECAF6B, 0x18C
    .global gDataPtr_08ECB0F7
gDataPtr_08ECB0F7:
    .incbin "baserom.gba", 0xECB0F7, 0x4
    .global gDataPtr_08ECB0FB
gDataPtr_08ECB0FB:
    .incbin "baserom.gba", 0xECB0FB, 0x1F4
    .global gDataPtr_08ECB2EF
gDataPtr_08ECB2EF:
    .incbin "baserom.gba", 0xECB2EF, 0x281
    .global gDataPtr_08ECB570
gDataPtr_08ECB570:
    .incbin "baserom.gba", 0xECB570, 0x4
    .global gDataPtr_08ECB574
gDataPtr_08ECB574:
    .incbin "baserom.gba", 0xECB574, 0x419
    .global gDataPtr_08ECB98D
gDataPtr_08ECB98D:
    .incbin "baserom.gba", 0xECB98D, 0x6FB
    .global gDataPtr_08ECC088
gDataPtr_08ECC088:
    .incbin "baserom.gba", 0xECC088, 0x2E2
    .global gDataPtr_08ECC36A
gDataPtr_08ECC36A:
    .incbin "baserom.gba", 0xECC36A, 0x310
    .global gDataPtr_08ECC67A
gDataPtr_08ECC67A:
    .incbin "baserom.gba", 0xECC67A, 0x184
    .global gDataPtr_08ECC7FE
gDataPtr_08ECC7FE:
    .incbin "baserom.gba", 0xECC7FE, 0x21C
    .global gDataPtr_08ECCA1A
gDataPtr_08ECCA1A:
    .incbin "baserom.gba", 0xECCA1A, 0xA52
    .global gDataPtr_08ECD46C
gDataPtr_08ECD46C:
    .incbin "baserom.gba", 0xECD46C, 0x36C
    .global gDataPtr_08ECD7D8
gDataPtr_08ECD7D8:
    .4byte gDataPtr_08EC9CC0
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ECD7E4
gDataPtr_08ECD7E4:
    .4byte gDataPtr_08EC9E37
    .4byte gDataPtr_08ECD7FC
    .4byte gDataPtr_08ECD820
    .global gDataPtr_08ECD7F0
gDataPtr_08ECD7F0:
    .4byte gDataPtr_08EC9E3B
    .4byte gDataPtr_08ECD7FC
    .4byte gDataPtr_08ECD82C
    .global gDataPtr_08ECD7FC
gDataPtr_08ECD7FC:
    .4byte gDataPtr_08EC9E3F
    .4byte gDataPtr_08ECD808
    .4byte gDataPtr_08ECD814
    .global gDataPtr_08ECD808
gDataPtr_08ECD808:
    .4byte gDataPtr_08ECA212
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ECD814
gDataPtr_08ECD814:
    .4byte gDataPtr_08ECA634
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ECD820
gDataPtr_08ECD820:
    .4byte gDataPtr_08ECAC72
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ECD82C
gDataPtr_08ECD82C:
    .4byte gDataPtr_08ECAE4D
    .4byte gDataPtr_08ECD838
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08ECD838
gDataPtr_08ECD838:
    .4byte gDataPtr_08ECAF6B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ECD844
gDataPtr_08ECD844:
    .4byte gDataPtr_08ECB0F7
    .4byte gDataPtr_08ECD850
    .4byte gDataPtr_08ECD85C
    .global gDataPtr_08ECD850
gDataPtr_08ECD850:
    .4byte gDataPtr_08ECB0FB
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ECD85C
gDataPtr_08ECD85C:
    .4byte gDataPtr_08ECB2EF
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ECD868
gDataPtr_08ECD868:
    .4byte gDataPtr_08ECB570
    .4byte gDataPtr_08ECD874
    .4byte gDataPtr_08ECD88C
    .global gDataPtr_08ECD874
gDataPtr_08ECD874:
    .4byte gDataPtr_08ECB574
    .4byte gDataPtr_08ECD880
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08ECD880
gDataPtr_08ECD880:
    .4byte gDataPtr_08ECB98D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ECD88C
gDataPtr_08ECD88C:
    .4byte gDataPtr_08ECC088
    .4byte gDataPtr_08ECD898
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08ECD898
gDataPtr_08ECD898:
    .4byte gDataPtr_08ECC36A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ECD8A4
gDataPtr_08ECD8A4:
    .4byte gDataPtr_08ECC67A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ECD8B0
gDataPtr_08ECD8B0:
    .4byte gDataPtr_08ECC7FE
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ECD8BC
gDataPtr_08ECD8BC:
    .4byte gDataPtr_08ECCA1A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ECD8C8
gDataPtr_08ECD8C8:
    .4byte gDataPtr_08ECD46C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ECD8D4
gDataPtr_08ECD8D4:
    .incbin "baserom.gba", 0xECD8D4, 0x192
    .global gDataPtr_08ECDA66
gDataPtr_08ECDA66:
    .incbin "baserom.gba", 0xECDA66, 0x1B4
    .global gDataPtr_08ECDC1A
gDataPtr_08ECDC1A:
    .incbin "baserom.gba", 0xECDC1A, 0x4
    .global gDataPtr_08ECDC1E
gDataPtr_08ECDC1E:
    .incbin "baserom.gba", 0xECDC1E, 0x361
    .global gDataPtr_08ECDF7F
gDataPtr_08ECDF7F:
    .incbin "baserom.gba", 0xECDF7F, 0x141
    .global gDataPtr_08ECE0C0
gDataPtr_08ECE0C0:
    .incbin "baserom.gba", 0xECE0C0, 0x20A
    .global gDataPtr_08ECE2CA
gDataPtr_08ECE2CA:
    .incbin "baserom.gba", 0xECE2CA, 0x4
    .global gDataPtr_08ECE2CE
gDataPtr_08ECE2CE:
    .incbin "baserom.gba", 0xECE2CE, 0x381
    .global gDataPtr_08ECE64F
gDataPtr_08ECE64F:
    .incbin "baserom.gba", 0xECE64F, 0x215
    .global gDataPtr_08ECE864
gDataPtr_08ECE864:
    .incbin "baserom.gba", 0xECE864, 0x4
    .global gDataPtr_08ECE868
gDataPtr_08ECE868:
    .incbin "baserom.gba", 0xECE868, 0x169
    .global gDataPtr_08ECE9D1
gDataPtr_08ECE9D1:
    .incbin "baserom.gba", 0xECE9D1, 0x9C0
    .global gDataPtr_08ECF391
gDataPtr_08ECF391:
    .incbin "baserom.gba", 0xECF391, 0x156
    .global gDataPtr_08ECF4E7
gDataPtr_08ECF4E7:
    .incbin "baserom.gba", 0xECF4E7, 0x2B4
    .global gDataPtr_08ECF79B
gDataPtr_08ECF79B:
    .incbin "baserom.gba", 0xECF79B, 0x570
    .global gDataPtr_08ECFD0B
gDataPtr_08ECFD0B:
    .incbin "baserom.gba", 0xECFD0B, 0x87D
    .global gDataPtr_08ED0588
gDataPtr_08ED0588:
    .incbin "baserom.gba", 0xED0588, 0x15E
    .global gDataPtr_08ED06E6
gDataPtr_08ED06E6:
    .incbin "baserom.gba", 0xED06E6, 0x1C9
    .global gDataPtr_08ED08AF
gDataPtr_08ED08AF:
    .incbin "baserom.gba", 0xED08AF, 0x16C
    .global gDataPtr_08ED0A1B
gDataPtr_08ED0A1B:
    .incbin "baserom.gba", 0xED0A1B, 0x4
    .global gDataPtr_08ED0A1F
gDataPtr_08ED0A1F:
    .incbin "baserom.gba", 0xED0A1F, 0x9B
    .global gDataPtr_08ED0ABA
gDataPtr_08ED0ABA:
    .incbin "baserom.gba", 0xED0ABA, 0x1D2
    .global gDataPtr_08ED0C8C
gDataPtr_08ED0C8C:
    .incbin "baserom.gba", 0xED0C8C, 0x4
    .global gDataPtr_08ED0C90
gDataPtr_08ED0C90:
    .incbin "baserom.gba", 0xED0C90, 0x9D
    .global gDataPtr_08ED0D2D
gDataPtr_08ED0D2D:
    .incbin "baserom.gba", 0xED0D2D, 0x1F0
    .global gDataPtr_08ED0F1D
gDataPtr_08ED0F1D:
    .incbin "baserom.gba", 0xED0F1D, 0x41E
    .global gDataPtr_08ED133B
gDataPtr_08ED133B:
    .incbin "baserom.gba", 0xED133B, 0x17F
    .global gDataPtr_08ED14BA
gDataPtr_08ED14BA:
    .incbin "baserom.gba", 0xED14BA, 0x65
    .global gDataPtr_08ED151F
gDataPtr_08ED151F:
    .incbin "baserom.gba", 0xED151F, 0x121
    .global gDataPtr_08ED1640
gDataPtr_08ED1640:
    .4byte gDataPtr_08ECD8D4
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED164C
gDataPtr_08ED164C:
    .4byte gDataPtr_08ECDA66
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED1658
gDataPtr_08ED1658:
    .4byte gDataPtr_08ECDC1A
    .4byte gDataPtr_08ED1664
    .4byte gDataPtr_08ED167C
    .global gDataPtr_08ED1664
gDataPtr_08ED1664:
    .4byte gDataPtr_08ECDC1E
    .4byte gDataPtr_08ED1670
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08ED1670
gDataPtr_08ED1670:
    .4byte gDataPtr_08ECDF7F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED167C
gDataPtr_08ED167C:
    .4byte gDataPtr_08ECE0C0
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED1688
gDataPtr_08ED1688:
    .4byte gDataPtr_08ECE2CA
    .4byte gDataPtr_08ED1694
    .4byte gDataPtr_08ED16A0
    .global gDataPtr_08ED1694
gDataPtr_08ED1694:
    .4byte gDataPtr_08ECE2CE
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED16A0
gDataPtr_08ED16A0:
    .4byte gDataPtr_08ECE64F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED16AC
gDataPtr_08ED16AC:
    .4byte gDataPtr_08ECE864
    .4byte gDataPtr_08ED16B8
    .4byte gDataPtr_08ED16D0
    .global gDataPtr_08ED16B8
gDataPtr_08ED16B8:
    .4byte gDataPtr_08ECE868
    .4byte gDataPtr_08ED16C4
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08ED16C4
gDataPtr_08ED16C4:
    .4byte gDataPtr_08ECE9D1
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED16D0
gDataPtr_08ED16D0:
    .4byte gDataPtr_08ECF391
    .4byte gDataPtr_08ED16DC
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08ED16DC
gDataPtr_08ED16DC:
    .4byte gDataPtr_08ECF4E7
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED16E8
gDataPtr_08ED16E8:
    .4byte gDataPtr_08ECF79B
    .4byte gDataPtr_08ED16F4
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08ED16F4
gDataPtr_08ED16F4:
    .4byte gDataPtr_08ECFD0B
    .4byte gDataPtr_08ED1700
    .4byte gDataPtr_08ED170C
    .global gDataPtr_08ED1700
gDataPtr_08ED1700:
    .4byte gDataPtr_08ED0588
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED170C
gDataPtr_08ED170C:
    .4byte gDataPtr_08ED06E6
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED1718
gDataPtr_08ED1718:
    .4byte gDataPtr_08ED08AF
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED1724
gDataPtr_08ED1724:
    .4byte gDataPtr_08ED0A1B
    .4byte gDataPtr_08ED1730
    .4byte gDataPtr_08ED1718
    .global gDataPtr_08ED1730
gDataPtr_08ED1730:
    .4byte gDataPtr_08ED0A1F
    .4byte gDataPtr_08ED173C
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08ED173C
gDataPtr_08ED173C:
    .4byte gDataPtr_08ED0ABA
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED1748
gDataPtr_08ED1748:
    .4byte gDataPtr_08ED0C8C
    .4byte gDataPtr_08ED1754
    .4byte gDataPtr_08ED1718
    .global gDataPtr_08ED1754
gDataPtr_08ED1754:
    .4byte gDataPtr_08ED0C90
    .4byte gDataPtr_08ED1760
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08ED1760
gDataPtr_08ED1760:
    .4byte gDataPtr_08ED0D2D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED176C
gDataPtr_08ED176C:
    .4byte gDataPtr_08ED0F1D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED1778
gDataPtr_08ED1778:
    .4byte gDataPtr_08ED133B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED1784
gDataPtr_08ED1784:
    .4byte gDataPtr_08ED14BA
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED1790
gDataPtr_08ED1790:
    .4byte gDataPtr_08ED151F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED179C
gDataPtr_08ED179C:
    .incbin "baserom.gba", 0xED179C, 0x68C
    .global gDataPtr_08ED1E28
gDataPtr_08ED1E28:
    .incbin "baserom.gba", 0xED1E28, 0xE3
    .global gDataPtr_08ED1F0B
gDataPtr_08ED1F0B:
    .incbin "baserom.gba", 0xED1F0B, 0x182
    .global gDataPtr_08ED208D
gDataPtr_08ED208D:
    .incbin "baserom.gba", 0xED208D, 0x9AE
    .global gDataPtr_08ED2A3B
gDataPtr_08ED2A3B:
    .incbin "baserom.gba", 0xED2A3B, 0x926
    .global gDataPtr_08ED3361
gDataPtr_08ED3361:
    .incbin "baserom.gba", 0xED3361, 0x1D8
    .global gDataPtr_08ED3539
gDataPtr_08ED3539:
    .incbin "baserom.gba", 0xED3539, 0x2B
    .global gDataPtr_08ED3564
gDataPtr_08ED3564:
    .incbin "baserom.gba", 0xED3564, 0x2B9
    .global gDataPtr_08ED381D
gDataPtr_08ED381D:
    .incbin "baserom.gba", 0xED381D, 0xF9
    .global gDataPtr_08ED3916
gDataPtr_08ED3916:
    .incbin "baserom.gba", 0xED3916, 0x93
    .global gDataPtr_08ED39A9
gDataPtr_08ED39A9:
    .incbin "baserom.gba", 0xED39A9, 0xF5
    .global gDataPtr_08ED3A9E
gDataPtr_08ED3A9E:
    .incbin "baserom.gba", 0xED3A9E, 0x40
    .global gDataPtr_08ED3ADE
gDataPtr_08ED3ADE:
    .incbin "baserom.gba", 0xED3ADE, 0x205
    .global gDataPtr_08ED3CE3
gDataPtr_08ED3CE3:
    .incbin "baserom.gba", 0xED3CE3, 0x3EE
    .global gDataPtr_08ED40D1
gDataPtr_08ED40D1:
    .incbin "baserom.gba", 0xED40D1, 0xD7
    .global gDataPtr_08ED41A8
gDataPtr_08ED41A8:
    .incbin "baserom.gba", 0xED41A8, 0x106
    .global gDataPtr_08ED42AE
gDataPtr_08ED42AE:
    .incbin "baserom.gba", 0xED42AE, 0x2C1
    .global gDataPtr_08ED456F
gDataPtr_08ED456F:
    .incbin "baserom.gba", 0xED456F, 0x511
    .global gDataPtr_08ED4A80
gDataPtr_08ED4A80:
    .4byte gDataPtr_08ED179C
    .4byte gDataPtr_08ED4A8C
    .4byte gDataPtr_08ED4A98
    .global gDataPtr_08ED4A8C
gDataPtr_08ED4A8C:
    .4byte gDataPtr_08ED1E28
    .4byte gDataPtr_08ED4AA4
    .4byte gNullScript
    .global gDataPtr_08ED4A98
gDataPtr_08ED4A98:
    .4byte gDataPtr_08ED1F0B
    .4byte gDataPtr_08ED4AA4
    .4byte gNullScript
    .global gDataPtr_08ED4AA4
gDataPtr_08ED4AA4:
    .4byte gDataPtr_08ED208D
    .4byte gDataPtr_08ED4AB0
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08ED4AB0
gDataPtr_08ED4AB0:
    .4byte gDataPtr_08ED2A3B
    .4byte gDataPtr_08F04250
    .4byte gNullScript
    .global gDataPtr_08ED4ABC
gDataPtr_08ED4ABC:
    .4byte gDataPtr_08ED3361
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED4AC8
gDataPtr_08ED4AC8:
    .4byte gDataPtr_08ED3539
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED4AD4
gDataPtr_08ED4AD4:
    .4byte gDataPtr_08ED3564
    .4byte gDataPtr_08ED4AE0
    .4byte gNullScript
    .global gDataPtr_08ED4AE0
gDataPtr_08ED4AE0:
    .4byte gDataPtr_08ED381D
    .4byte gDataPtr_08ED4AEC
    .4byte gDataPtr_08ED4AF8
    .global gDataPtr_08ED4AEC
gDataPtr_08ED4AEC:
    .4byte gDataPtr_08ED3916
    .4byte gDataPtr_08ED4B04
    .4byte gNullScript
    .global gDataPtr_08ED4AF8
gDataPtr_08ED4AF8:
    .4byte gDataPtr_08ED39A9
    .4byte gDataPtr_08ED4B04
    .4byte gNullScript
    .global gDataPtr_08ED4B04
gDataPtr_08ED4B04:
    .4byte gDataPtr_08ED3A9E
    .4byte gDataPtr_08ED4B10
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08ED4B10
gDataPtr_08ED4B10:
    .4byte gDataPtr_08ED3ADE
    .4byte gDataPtr_08ED4B1C
    .4byte gNullScript
    .global gDataPtr_08ED4B1C
gDataPtr_08ED4B1C:
    .4byte gDataPtr_08ED3CE3
    .4byte gDataPtr_08ED4B28
    .4byte gDataPtr_08ED4B34
    .global gDataPtr_08ED4B28
gDataPtr_08ED4B28:
    .4byte gDataPtr_08ED40D1
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED4B34
gDataPtr_08ED4B34:
    .4byte gDataPtr_08ED41A8
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED4B40
gDataPtr_08ED4B40:
    .4byte gDataPtr_08ED42AE
    .4byte gDataPtr_08ED4B4C
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08ED4B4C
gDataPtr_08ED4B4C:
    .4byte gDataPtr_08ED456F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED4B58
gDataPtr_08ED4B58:
    .incbin "baserom.gba", 0xED4B58, 0x596
    .global gDataPtr_08ED50EE
gDataPtr_08ED50EE:
    .incbin "baserom.gba", 0xED50EE, 0x4FC
    .global gDataPtr_08ED55EA
gDataPtr_08ED55EA:
    .incbin "baserom.gba", 0xED55EA, 0x6
    .global gDataPtr_08ED55F0
gDataPtr_08ED55F0:
    .4byte gDataPtr_08ED4B58
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED55FC
gDataPtr_08ED55FC:
    .4byte gDataPtr_08ED50EE
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED5608
gDataPtr_08ED5608:
    .4byte gDataPtr_08ED55EA
    .4byte gDataPtr_08F04244
    .4byte gNullScript
    .global gDataPtr_08ED5614
gDataPtr_08ED5614:
    .incbin "baserom.gba", 0xED5614, 0x250
    .global gDataPtr_08ED5864
gDataPtr_08ED5864:
    .incbin "baserom.gba", 0xED5864, 0x284
    .global gDataPtr_08ED5AE8
gDataPtr_08ED5AE8:
    .incbin "baserom.gba", 0xED5AE8, 0x3D6
    .global gDataPtr_08ED5EBE
gDataPtr_08ED5EBE:
    .incbin "baserom.gba", 0xED5EBE, 0x5FF
    .global gDataPtr_08ED64BD
gDataPtr_08ED64BD:
    .incbin "baserom.gba", 0xED64BD, 0x84B
    .global gDataPtr_08ED6D08
gDataPtr_08ED6D08:
    .incbin "baserom.gba", 0xED6D08, 0x135
    .global gDataPtr_08ED6E3D
gDataPtr_08ED6E3D:
    .incbin "baserom.gba", 0xED6E3D, 0x155
    .global gDataPtr_08ED6F92
gDataPtr_08ED6F92:
    .incbin "baserom.gba", 0xED6F92, 0xF1
    .global gDataPtr_08ED7083
gDataPtr_08ED7083:
    .incbin "baserom.gba", 0xED7083, 0x155
    .global gDataPtr_08ED71D8
gDataPtr_08ED71D8:
    .incbin "baserom.gba", 0xED71D8, 0x266
    .global gDataPtr_08ED743E
gDataPtr_08ED743E:
    .incbin "baserom.gba", 0xED743E, 0x18A
    .global gDataPtr_08ED75C8
gDataPtr_08ED75C8:
    .incbin "baserom.gba", 0xED75C8, 0xF1
    .global gDataPtr_08ED76B9
gDataPtr_08ED76B9:
    .incbin "baserom.gba", 0xED76B9, 0x178
    .global gDataPtr_08ED7831
gDataPtr_08ED7831:
    .incbin "baserom.gba", 0xED7831, 0xF1
    .global gDataPtr_08ED7922
gDataPtr_08ED7922:
    .incbin "baserom.gba", 0xED7922, 0x178
    .global gDataPtr_08ED7A9A
gDataPtr_08ED7A9A:
    .incbin "baserom.gba", 0xED7A9A, 0x10A
    .global gDataPtr_08ED7BA4
gDataPtr_08ED7BA4:
    .incbin "baserom.gba", 0xED7BA4, 0x4
    .global gDataPtr_08ED7BA8
gDataPtr_08ED7BA8:
    .incbin "baserom.gba", 0xED7BA8, 0x4
    .global gDataPtr_08ED7BAC
gDataPtr_08ED7BAC:
    .incbin "baserom.gba", 0xED7BAC, 0x7
    .global gDataPtr_08ED7BB3
gDataPtr_08ED7BB3:
    .incbin "baserom.gba", 0xED7BB3, 0x7
    .global gDataPtr_08ED7BBA
gDataPtr_08ED7BBA:
    .incbin "baserom.gba", 0xED7BBA, 0x4
    .global gDataPtr_08ED7BBE
gDataPtr_08ED7BBE:
    .incbin "baserom.gba", 0xED7BBE, 0xA
    .global gDataPtr_08ED7BC8
gDataPtr_08ED7BC8:
    .incbin "baserom.gba", 0xED7BC8, 0xA
    .global gDataPtr_08ED7BD2
gDataPtr_08ED7BD2:
    .incbin "baserom.gba", 0xED7BD2, 0xA
    .global gDataPtr_08ED7BDC
gDataPtr_08ED7BDC:
    .4byte gDataPtr_08ED5614
    .4byte gDataPtr_08ED7BE8
    .4byte gDataPtr_08ED7BF4
    .global gDataPtr_08ED7BE8
gDataPtr_08ED7BE8:
    .4byte gDataPtr_08ED5864
    .4byte gDataPtr_08ED7C00
    .4byte gNullScript
    .global gDataPtr_08ED7BF4
gDataPtr_08ED7BF4:
    .4byte gDataPtr_08ED5AE8
    .4byte gDataPtr_08ED7C00
    .4byte gNullScript
    .global gDataPtr_08ED7C00
gDataPtr_08ED7C00:
    .4byte gDataPtr_08ED5EBE
    .4byte gDataPtr_08ED7C0C
    .4byte gNullScript
    .global gDataPtr_08ED7C0C
gDataPtr_08ED7C0C:
    .4byte gDataPtr_08ED64BD
    .4byte gDataPtr_08ED7C18
    .4byte gDataPtr_08ED7CF0
    .global gDataPtr_08ED7C18
gDataPtr_08ED7C18:
    .4byte gDataPtr_08ED6D08
    .4byte gDataPtr_08ED7C24
    .4byte gNullScript
    .global gDataPtr_08ED7C24
gDataPtr_08ED7C24:
    .4byte gDataPtr_08ED6E3D
    .4byte gDataPtr_08ED7C30
    .4byte gDataPtr_08ED7CF0
    .global gDataPtr_08ED7C30
gDataPtr_08ED7C30:
    .4byte gDataPtr_08ED6F92
    .4byte gDataPtr_08ED7C3C
    .4byte gNullScript
    .global gDataPtr_08ED7C3C
gDataPtr_08ED7C3C:
    .4byte gDataPtr_08ED7083
    .4byte gDataPtr_08ED7C48
    .4byte gDataPtr_08ED7CF0
    .global gDataPtr_08ED7C48
gDataPtr_08ED7C48:
    .4byte gDataPtr_08ED71D8
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED7C54
gDataPtr_08ED7C54:
    .4byte gDataPtr_08ED743E
    .4byte gDataPtr_08ED7C60
    .4byte gDataPtr_08ED7CF0
    .global gDataPtr_08ED7C60
gDataPtr_08ED7C60:
    .4byte gDataPtr_08ED75C8
    .4byte gDataPtr_08ED7C6C
    .4byte gNullScript
    .global gDataPtr_08ED7C6C
gDataPtr_08ED7C6C:
    .4byte gDataPtr_08ED76B9
    .4byte gDataPtr_08ED7C78
    .4byte gDataPtr_08ED7CF0
    .global gDataPtr_08ED7C78
gDataPtr_08ED7C78:
    .4byte gDataPtr_08ED7831
    .4byte gDataPtr_08ED7C84
    .4byte gNullScript
    .global gDataPtr_08ED7C84
gDataPtr_08ED7C84:
    .4byte gDataPtr_08ED7922
    .4byte gDataPtr_08ED7C90
    .4byte gDataPtr_08ED7CF0
    .global gDataPtr_08ED7C90
gDataPtr_08ED7C90:
    .4byte gDataPtr_08ED7A9A
    .4byte gDataPtr_08ED7C9C
    .4byte gNullScript
    .global gDataPtr_08ED7C9C
gDataPtr_08ED7C9C:
    .4byte gDataPtr_08ED7BA4
    .4byte gDataPtr_08ED7CA8
    .4byte gDataPtr_08ED7CCC
    .global gDataPtr_08ED7CA8
gDataPtr_08ED7CA8:
    .4byte gDataPtr_08ED7BA8
    .4byte gDataPtr_08ED7CB4
    .4byte gDataPtr_08ED7CC0
    .global gDataPtr_08ED7CB4
gDataPtr_08ED7CB4:
    .4byte gDataPtr_08ED7BAC
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED7CC0
gDataPtr_08ED7CC0:
    .4byte gDataPtr_08ED7BB3
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED7CCC
gDataPtr_08ED7CCC:
    .4byte gDataPtr_08ED7BBA
    .4byte gDataPtr_08ED7CD8
    .4byte gDataPtr_08ED7CE4
    .global gDataPtr_08ED7CD8
gDataPtr_08ED7CD8:
    .4byte gDataPtr_08ED7BBE
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED7CE4
gDataPtr_08ED7CE4:
    .4byte gDataPtr_08ED7BC8
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED7CF0
gDataPtr_08ED7CF0:
    .4byte gDataPtr_08ED7BD2
    .4byte gDataPtr_08F0404C
    .4byte gNullScript
    .global gDataPtr_08ED7CFC
gDataPtr_08ED7CFC:
    .incbin "baserom.gba", 0xED7CFC, 0x4AE
    .global gDataPtr_08ED81AA
gDataPtr_08ED81AA:
    .incbin "baserom.gba", 0xED81AA, 0x94
    .global gDataPtr_08ED823E
gDataPtr_08ED823E:
    .incbin "baserom.gba", 0xED823E, 0x1F
    .global gDataPtr_08ED825D
gDataPtr_08ED825D:
    .incbin "baserom.gba", 0xED825D, 0x1F
    .global gDataPtr_08ED827C
gDataPtr_08ED827C:
    .incbin "baserom.gba", 0xED827C, 0x4
    .global gDataPtr_08ED8280
gDataPtr_08ED8280:
    .incbin "baserom.gba", 0xED8280, 0x7
    .global gDataPtr_08ED8287
gDataPtr_08ED8287:
    .incbin "baserom.gba", 0xED8287, 0x4C4
    .global gDataPtr_08ED874B
gDataPtr_08ED874B:
    .incbin "baserom.gba", 0xED874B, 0x108
    .global gDataPtr_08ED8853
gDataPtr_08ED8853:
    .incbin "baserom.gba", 0xED8853, 0xEE
    .global gDataPtr_08ED8941
gDataPtr_08ED8941:
    .incbin "baserom.gba", 0xED8941, 0xD8
    .global gDataPtr_08ED8A19
gDataPtr_08ED8A19:
    .incbin "baserom.gba", 0xED8A19, 0xA8
    .global gDataPtr_08ED8AC1
gDataPtr_08ED8AC1:
    .incbin "baserom.gba", 0xED8AC1, 0x689
    .global gDataPtr_08ED914A
gDataPtr_08ED914A:
    .incbin "baserom.gba", 0xED914A, 0x2C0
    .global gDataPtr_08ED940A
gDataPtr_08ED940A:
    .incbin "baserom.gba", 0xED940A, 0xF9
    .global gDataPtr_08ED9503
gDataPtr_08ED9503:
    .incbin "baserom.gba", 0xED9503, 0x294
    .global gDataPtr_08ED9797
gDataPtr_08ED9797:
    .incbin "baserom.gba", 0xED9797, 0x294
    .global gDataPtr_08ED9A2B
gDataPtr_08ED9A2B:
    .incbin "baserom.gba", 0xED9A2B, 0x7
    .global gDataPtr_08ED9A32
gDataPtr_08ED9A32:
    .incbin "baserom.gba", 0xED9A32, 0x7
    .global gDataPtr_08ED9A39
gDataPtr_08ED9A39:
    .incbin "baserom.gba", 0xED9A39, 0x199
    .global gDataPtr_08ED9BD2
gDataPtr_08ED9BD2:
    .incbin "baserom.gba", 0xED9BD2, 0x199
    .global gDataPtr_08ED9D6B
gDataPtr_08ED9D6B:
    .incbin "baserom.gba", 0xED9D6B, 0x5
    .global gDataPtr_08ED9D70
gDataPtr_08ED9D70:
    .4byte gDataPtr_08ED7CFC
    .4byte gDataPtr_08ED9D7C
    .4byte gNullScript
    .global gDataPtr_08ED9D7C
gDataPtr_08ED9D7C:
    .4byte gDataPtr_08ED81AA
    .4byte gDataPtr_08ED9D88
    .4byte gDataPtr_08ED9D94
    .global gDataPtr_08ED9D88
gDataPtr_08ED9D88:
    .4byte gDataPtr_08ED823E
    .4byte gDataPtr_08ED9DA0
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08ED9D94
gDataPtr_08ED9D94:
    .4byte gDataPtr_08ED825D
    .4byte gDataPtr_08ED9DAC
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08ED9DA0
gDataPtr_08ED9DA0:
    .4byte gDataPtr_08ED827C
    .4byte gDataPtr_08ED9DB8
    .4byte gDataPtr_08ED9E18
    .global gDataPtr_08ED9DAC
gDataPtr_08ED9DAC:
    .4byte gDataPtr_08ED8280
    .4byte gDataPtr_08ED9DB8
    .4byte gDataPtr_08ED9E24
    .global gDataPtr_08ED9DB8
gDataPtr_08ED9DB8:
    .4byte gDataPtr_08ED8287
    .4byte gDataPtr_08ED9DC4
    .4byte gNullScript
    .global gDataPtr_08ED9DC4
gDataPtr_08ED9DC4:
    .4byte gDataPtr_08ED874B
    .4byte gDataPtr_08ED9DD0
    .4byte gNullScript
    .global gDataPtr_08ED9DD0
gDataPtr_08ED9DD0:
    .4byte gDataPtr_08ED8853
    .4byte gDataPtr_08ED9DDC
    .4byte gDataPtr_08ED9DE8
    .global gDataPtr_08ED9DDC
gDataPtr_08ED9DDC:
    .4byte gDataPtr_08ED8941
    .4byte gDataPtr_08ED9DF4
    .4byte gNullScript
    .global gDataPtr_08ED9DE8
gDataPtr_08ED9DE8:
    .4byte gDataPtr_08ED8A19
    .4byte gDataPtr_08ED9DF4
    .4byte gNullScript
    .global gDataPtr_08ED9DF4
gDataPtr_08ED9DF4:
    .4byte gDataPtr_08ED8AC1
    .4byte gDataPtr_08ED9E00
    .4byte gNullScript
    .global gDataPtr_08ED9E00
gDataPtr_08ED9E00:
    .4byte gDataPtr_08ED914A
    .4byte gDataPtr_08ED9E0C
    .4byte gNullScript
    .global gDataPtr_08ED9E0C
gDataPtr_08ED9E0C:
    .4byte gDataPtr_08ED940A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED9E18
gDataPtr_08ED9E18:
    .4byte gDataPtr_08ED9503
    .4byte gDataPtr_08ED9E30
    .4byte gDataPtr_08ED9E3C
    .global gDataPtr_08ED9E24
gDataPtr_08ED9E24:
    .4byte gDataPtr_08ED9797
    .4byte gDataPtr_08ED9E30
    .4byte gDataPtr_08ED9E3C
    .global gDataPtr_08ED9E30
gDataPtr_08ED9E30:
    .4byte gDataPtr_08ED9A2B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED9E3C
gDataPtr_08ED9E3C:
    .4byte gDataPtr_08ED9A32
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED9E48
gDataPtr_08ED9E48:
    .4byte gDataPtr_08ED9A39
    .4byte gDataPtr_08ED9DC4
    .4byte gNullScript
    .global gDataPtr_08ED9E54
gDataPtr_08ED9E54:
    .4byte gDataPtr_08ED9BD2
    .4byte gDataPtr_08ED9DC4
    .4byte gNullScript
    .global gDataPtr_08ED9E60
gDataPtr_08ED9E60:
    .4byte gDataPtr_08ED9D6B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08ED9E6C
gDataPtr_08ED9E6C:
    .incbin "baserom.gba", 0xED9E6C, 0x1D1
    .global gDataPtr_08EDA03D
gDataPtr_08EDA03D:
    .incbin "baserom.gba", 0xEDA03D, 0x1A5
    .global gDataPtr_08EDA1E2
gDataPtr_08EDA1E2:
    .incbin "baserom.gba", 0xEDA1E2, 0x13D
    .global gDataPtr_08EDA31F
gDataPtr_08EDA31F:
    .incbin "baserom.gba", 0xEDA31F, 0xED
    .global gDataPtr_08EDA40C
gDataPtr_08EDA40C:
    .incbin "baserom.gba", 0xEDA40C, 0x13D
    .global gDataPtr_08EDA549
gDataPtr_08EDA549:
    .incbin "baserom.gba", 0xEDA549, 0xEF
    .global gDataPtr_08EDA638
gDataPtr_08EDA638:
    .4byte gDataPtr_08ED9E6C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EDA644
gDataPtr_08EDA644:
    .4byte gDataPtr_08EDA03D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EDA650
gDataPtr_08EDA650:
    .4byte gDataPtr_08EDA1E2
    .4byte gDataPtr_08EDA65C
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EDA65C
gDataPtr_08EDA65C:
    .4byte gDataPtr_08EDA31F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EDA668
gDataPtr_08EDA668:
    .4byte gDataPtr_08EDA40C
    .4byte gDataPtr_08EDA674
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EDA674
gDataPtr_08EDA674:
    .4byte gDataPtr_08EDA549
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EDA680
gDataPtr_08EDA680:
    .incbin "baserom.gba", 0xEDA680, 0x13D
    .global gDataPtr_08EDA7BD
gDataPtr_08EDA7BD:
    .incbin "baserom.gba", 0xEDA7BD, 0xEF
    .global gDataPtr_08EDA8AC
gDataPtr_08EDA8AC:
    .4byte gDataPtr_08EDA680
    .4byte gDataPtr_08EDA8B8
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EDA8B8
gDataPtr_08EDA8B8:
    .4byte gDataPtr_08EDA7BD
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EDA8C4
gDataPtr_08EDA8C4:
    .incbin "baserom.gba", 0xEDA8C4, 0x13D
    .global gDataPtr_08EDAA01
gDataPtr_08EDAA01:
    .incbin "baserom.gba", 0xEDAA01, 0xEF
    .global gDataPtr_08EDAAF0
gDataPtr_08EDAAF0:
    .4byte gDataPtr_08EDA8C4
    .4byte gDataPtr_08EDAAFC
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EDAAFC
gDataPtr_08EDAAFC:
    .4byte gDataPtr_08EDAA01
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EDAB08
gDataPtr_08EDAB08:
    .incbin "baserom.gba", 0xEDAB08, 0x13D
    .global gDataPtr_08EDAC45
gDataPtr_08EDAC45:
    .incbin "baserom.gba", 0xEDAC45, 0xEF
    .global gDataPtr_08EDAD34
gDataPtr_08EDAD34:
    .4byte gDataPtr_08EDAB08
    .4byte gDataPtr_08EDAD40
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EDAD40
gDataPtr_08EDAD40:
    .4byte gDataPtr_08EDAC45
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EDAD4C
gDataPtr_08EDAD4C:
    .incbin "baserom.gba", 0xEDAD4C, 0x13D
    .global gDataPtr_08EDAE89
gDataPtr_08EDAE89:
    .incbin "baserom.gba", 0xEDAE89, 0xED
    .global gDataPtr_08EDAF76
gDataPtr_08EDAF76:
    .incbin "baserom.gba", 0xEDAF76, 0xE4
    .global gDataPtr_08EDB05A
gDataPtr_08EDB05A:
    .incbin "baserom.gba", 0xEDB05A, 0x12
    .global gDataPtr_08EDB06C
gDataPtr_08EDB06C:
    .4byte gDataPtr_08EDAD4C
    .4byte gDataPtr_08EDB078
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EDB078
gDataPtr_08EDB078:
    .4byte gDataPtr_08EDAE89
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EDB084
gDataPtr_08EDB084:
    .4byte gDataPtr_08EDAF76
    .4byte gDataPtr_08EDB090
    .4byte gNullScript
    .global gDataPtr_08EDB090
gDataPtr_08EDB090:
    .4byte gDataPtr_08EDB05A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EDB09C
gDataPtr_08EDB09C:
    .incbin "baserom.gba", 0xEDB09C, 0x31
    .global gDataPtr_08EDB0CD
gDataPtr_08EDB0CD:
    .incbin "baserom.gba", 0xEDB0CD, 0x31
    .global gDataPtr_08EDB0FE
gDataPtr_08EDB0FE:
    .incbin "baserom.gba", 0xEDB0FE, 0x293
    .global gDataPtr_08EDB391
gDataPtr_08EDB391:
    .incbin "baserom.gba", 0xEDB391, 0x27A
    .global gDataPtr_08EDB60B
gDataPtr_08EDB60B:
    .incbin "baserom.gba", 0xEDB60B, 0x1B4
    .global gDataPtr_08EDB7BF
gDataPtr_08EDB7BF:
    .incbin "baserom.gba", 0xEDB7BF, 0x1BB
    .global gDataPtr_08EDB97A
gDataPtr_08EDB97A:
    .incbin "baserom.gba", 0xEDB97A, 0x1AA
    .global gDataPtr_08EDBB24
gDataPtr_08EDBB24:
    .incbin "baserom.gba", 0xEDBB24, 0x631
    .global gDataPtr_08EDC155
gDataPtr_08EDC155:
    .incbin "baserom.gba", 0xEDC155, 0x58
    .global gDataPtr_08EDC1AD
gDataPtr_08EDC1AD:
    .incbin "baserom.gba", 0xEDC1AD, 0x306
    .global gDataPtr_08EDC4B3
gDataPtr_08EDC4B3:
    .incbin "baserom.gba", 0xEDC4B3, 0x301
    .global gDataPtr_08EDC7B4
gDataPtr_08EDC7B4:
    .incbin "baserom.gba", 0xEDC7B4, 0x669
    .global gDataPtr_08EDCE1D
gDataPtr_08EDCE1D:
    .incbin "baserom.gba", 0xEDCE1D, 0x66C
    .global gDataPtr_08EDD489
gDataPtr_08EDD489:
    .incbin "baserom.gba", 0xEDD489, 0x353
    .global gDataPtr_08EDD7DC
gDataPtr_08EDD7DC:
    .incbin "baserom.gba", 0xEDD7DC, 0x1B
    .global gDataPtr_08EDD7F7
gDataPtr_08EDD7F7:
    .incbin "baserom.gba", 0xEDD7F7, 0x4
    .global gDataPtr_08EDD7FB
gDataPtr_08EDD7FB:
    .incbin "baserom.gba", 0xEDD7FB, 0x16D
    .global gDataPtr_08EDD968
gDataPtr_08EDD968:
    .incbin "baserom.gba", 0xEDD968, 0x7
    .global gDataPtr_08EDD96F
gDataPtr_08EDD96F:
    .incbin "baserom.gba", 0xEDD96F, 0x7
    .global gDataPtr_08EDD976
gDataPtr_08EDD976:
    .incbin "baserom.gba", 0xEDD976, 0x184
    .global gDataPtr_08EDDAFA
gDataPtr_08EDDAFA:
    .incbin "baserom.gba", 0xEDDAFA, 0xA
    .global gDataPtr_08EDDB04
gDataPtr_08EDDB04:
    .incbin "baserom.gba", 0xEDDB04, 0x1B9
    .global gDataPtr_08EDDCBD
gDataPtr_08EDDCBD:
    .incbin "baserom.gba", 0xEDDCBD, 0xF
    .global gDataPtr_08EDDCCC
gDataPtr_08EDDCCC:
    .incbin "baserom.gba", 0xEDDCCC, 0xF
    .global gDataPtr_08EDDCDB
gDataPtr_08EDDCDB:
    .incbin "baserom.gba", 0xEDDCDB, 0xBC1
    .global gDataPtr_08EDE89C
gDataPtr_08EDE89C:
    .4byte gDataPtr_08EDB09C
    .4byte gDataPtr_08EDE8B4
    .4byte gNullScript
    .global gDataPtr_08EDE8A8
gDataPtr_08EDE8A8:
    .4byte gDataPtr_08EDB0CD
    .4byte gDataPtr_08EDE8B4
    .4byte gNullScript
    .global gDataPtr_08EDE8B4
gDataPtr_08EDE8B4:
    .4byte gDataPtr_08EDB0FE
    .4byte gDataPtr_08EDE8C0
    .4byte gDataPtr_08EDE8D8
    .global gDataPtr_08EDE8C0
gDataPtr_08EDE8C0:
    .4byte gDataPtr_08EDB391
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EDE8CC
gDataPtr_08EDE8CC:
    .4byte gDataPtr_08EDB60B
    .4byte gDataPtr_08EDE8F0
    .4byte gNullScript
    .global gDataPtr_08EDE8D8
gDataPtr_08EDE8D8:
    .4byte gDataPtr_08EDB7BF
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EDE8E4
gDataPtr_08EDE8E4:
    .4byte gDataPtr_08EDB97A
    .4byte gDataPtr_08EDE8F0
    .4byte gNullScript
    .global gDataPtr_08EDE8F0
gDataPtr_08EDE8F0:
    .4byte gDataPtr_08EDBB24
    .4byte gDataPtr_08EDE8FC
    .4byte gNullScript
    .global gDataPtr_08EDE8FC
gDataPtr_08EDE8FC:
    .4byte gDataPtr_08EDC155
    .4byte gDataPtr_08EDE908
    .4byte gDataPtr_08EDE914
    .global gDataPtr_08EDE908
gDataPtr_08EDE908:
    .4byte gDataPtr_08EDC1AD
    .4byte gDataPtr_08EDE920
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EDE914
gDataPtr_08EDE914:
    .4byte gDataPtr_08EDC4B3
    .4byte gDataPtr_08EDE92C
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EDE920
gDataPtr_08EDE920:
    .4byte gDataPtr_08EDC7B4
    .4byte gDataPtr_08EDE938
    .4byte gNullScript
    .global gDataPtr_08EDE92C
gDataPtr_08EDE92C:
    .4byte gDataPtr_08EDCE1D
    .4byte gDataPtr_08EDE938
    .4byte gNullScript
    .global gDataPtr_08EDE938
gDataPtr_08EDE938:
    .4byte gDataPtr_08EDD489
    .4byte gDataPtr_08EDE944
    .4byte gNullScript
    .global gDataPtr_08EDE944
gDataPtr_08EDE944:
    .4byte gDataPtr_08EDD7DC
    .4byte gDataPtr_08EDE950
    .4byte gNullScript
    .global gDataPtr_08EDE950
gDataPtr_08EDE950:
    .4byte gDataPtr_08EDD7F7
    .4byte gDataPtr_08EDE95C
    .4byte gDataPtr_08EDE98C
    .global gDataPtr_08EDE95C
gDataPtr_08EDE95C:
    .4byte gDataPtr_08EDD7FB
    .4byte gDataPtr_08EDE968
    .4byte gDataPtr_08EDE974
    .global gDataPtr_08EDE968
gDataPtr_08EDE968:
    .4byte gDataPtr_08EDD968
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EDE974
gDataPtr_08EDE974:
    .4byte gDataPtr_08EDD96F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EDE980
gDataPtr_08EDE980:
    .4byte gDataPtr_08EDD976
    .4byte gDataPtr_08EDE98C
    .4byte gNullScript
    .global gDataPtr_08EDE98C
gDataPtr_08EDE98C:
    .4byte gDataPtr_08EDDAFA
    .4byte gDataPtr_08EDE998
    .4byte gNullScript
    .global gDataPtr_08EDE998
gDataPtr_08EDE998:
    .4byte gDataPtr_08EDDB04
    .4byte gDataPtr_08EDE9A4
    .4byte gDataPtr_08EDE9B0
    .global gDataPtr_08EDE9A4
gDataPtr_08EDE9A4:
    .4byte gDataPtr_08EDDCBD
    .4byte gDataPtr_08EDE9BC
    .4byte gNullScript
    .global gDataPtr_08EDE9B0
gDataPtr_08EDE9B0:
    .4byte gDataPtr_08EDDCCC
    .4byte gDataPtr_08EDE9BC
    .4byte gNullScript
    .global gDataPtr_08EDE9BC
gDataPtr_08EDE9BC:
    .4byte gDataPtr_08EDDCDB
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EDE9C8
gDataPtr_08EDE9C8:
    .incbin "baserom.gba", 0xEDE9C8, 0x12D
    .global gDataPtr_08EDEAF5
gDataPtr_08EDEAF5:
    .incbin "baserom.gba", 0xEDEAF5, 0xDE
    .global gDataPtr_08EDEBD3
gDataPtr_08EDEBD3:
    .incbin "baserom.gba", 0xEDEBD3, 0x5
    .global gDataPtr_08EDEBD8
gDataPtr_08EDEBD8:
    .4byte gDataPtr_08EDE9C8
    .4byte gDataPtr_08EDEBE4
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EDEBE4
gDataPtr_08EDEBE4:
    .4byte gDataPtr_08EDEAF5
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EDEBF0
gDataPtr_08EDEBF0:
    .4byte gDataPtr_08EDEBD3
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EDEBFC
gDataPtr_08EDEBFC:
    .incbin "baserom.gba", 0xEDEBFC, 0x416
    .global gDataPtr_08EDF012
gDataPtr_08EDF012:
    .incbin "baserom.gba", 0xEDF012, 0x176
    .global gDataPtr_08EDF188
gDataPtr_08EDF188:
    .incbin "baserom.gba", 0xEDF188, 0xCAA
    .global gDataPtr_08EDFE32
gDataPtr_08EDFE32:
    .incbin "baserom.gba", 0xEDFE32, 0x4
    .global gDataPtr_08EDFE36
gDataPtr_08EDFE36:
    .incbin "baserom.gba", 0xEDFE36, 0x4
    .global gDataPtr_08EDFE3A
gDataPtr_08EDFE3A:
    .incbin "baserom.gba", 0xEDFE3A, 0x4
    .global gDataPtr_08EDFE3E
gDataPtr_08EDFE3E:
    .incbin "baserom.gba", 0xEDFE3E, 0x4
    .global gDataPtr_08EDFE42
gDataPtr_08EDFE42:
    .incbin "baserom.gba", 0xEDFE42, 0x4
    .global gDataPtr_08EDFE46
gDataPtr_08EDFE46:
    .incbin "baserom.gba", 0xEDFE46, 0x4
    .global gDataPtr_08EDFE4A
gDataPtr_08EDFE4A:
    .incbin "baserom.gba", 0xEDFE4A, 0x1E9
    .global gDataPtr_08EE0033
gDataPtr_08EE0033:
    .incbin "baserom.gba", 0xEE0033, 0x14F
    .global gDataPtr_08EE0182
gDataPtr_08EE0182:
    .incbin "baserom.gba", 0xEE0182, 0x2EE
    .global gDataPtr_08EE0470
gDataPtr_08EE0470:
    .incbin "baserom.gba", 0xEE0470, 0x30
    .global gDataPtr_08EE04A0
gDataPtr_08EE04A0:
    .4byte gDataPtr_08EDEBFC
    .4byte gDataPtr_08EE04AC
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EE04AC
gDataPtr_08EE04AC:
    .4byte gDataPtr_08EDF012
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE04B8
gDataPtr_08EE04B8:
    .4byte gDataPtr_08EDF188
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE04C4
gDataPtr_08EE04C4:
    .4byte gDataPtr_08EDFE32
    .4byte gDataPtr_08EE050C
    .4byte gDataPtr_08EE04D0
    .global gDataPtr_08EE04D0
gDataPtr_08EE04D0:
    .4byte gDataPtr_08EDFE36
    .4byte gDataPtr_08EE050C
    .4byte gDataPtr_08EE04DC
    .global gDataPtr_08EE04DC
gDataPtr_08EE04DC:
    .4byte gDataPtr_08EDFE3A
    .4byte gDataPtr_08EE050C
    .4byte gDataPtr_08EE04E8
    .global gDataPtr_08EE04E8
gDataPtr_08EE04E8:
    .4byte gDataPtr_08EDFE3E
    .4byte gDataPtr_08EE050C
    .4byte gDataPtr_08EE04F4
    .global gDataPtr_08EE04F4
gDataPtr_08EE04F4:
    .4byte gDataPtr_08EDFE42
    .4byte gDataPtr_08EE050C
    .4byte gDataPtr_08EE0500
    .global gDataPtr_08EE0500
gDataPtr_08EE0500:
    .4byte gDataPtr_08EDFE46
    .4byte gDataPtr_08EE050C
    .4byte gDataPtr_08EE0518
    .global gDataPtr_08EE050C
gDataPtr_08EE050C:
    .4byte gDataPtr_08EDFE4A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE0518
gDataPtr_08EE0518:
    .4byte gDataPtr_08EE0033
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE0524
gDataPtr_08EE0524:
    .4byte gDataPtr_08EE0182
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE0530
gDataPtr_08EE0530:
    .4byte gDataPtr_08EE0470
    .4byte gNullScript
    .4byte gNullScript
    .incbin "baserom.gba", 0xEE053C, 0x23C
    .global gDataPtr_08EE0778
gDataPtr_08EE0778:
    .incbin "baserom.gba", 0xEE0778, 0xBE
    .global gDataPtr_08EE0836
gDataPtr_08EE0836:
    .incbin "baserom.gba", 0xEE0836, 0x4
    .global gDataPtr_08EE083A
gDataPtr_08EE083A:
    .incbin "baserom.gba", 0xEE083A, 0x7
    .global gDataPtr_08EE0841
gDataPtr_08EE0841:
    .incbin "baserom.gba", 0xEE0841, 0x7
    .global gDataPtr_08EE0848
gDataPtr_08EE0848:
    .incbin "baserom.gba", 0xEE0848, 0x10
    .global gDataPtr_08EE0858
gDataPtr_08EE0858:
    .incbin "baserom.gba", 0xEE0858, 0x4
    .global gDataPtr_08EE085C
gDataPtr_08EE085C:
    .incbin "baserom.gba", 0xEE085C, 0x197
    .global gDataPtr_08EE09F3
gDataPtr_08EE09F3:
    .incbin "baserom.gba", 0xEE09F3, 0x1D5
    .global gDataPtr_08EE0BC8
gDataPtr_08EE0BC8:
    .incbin "baserom.gba", 0xEE0BC8, 0xCE
    .global gDataPtr_08EE0C96
gDataPtr_08EE0C96:
    .incbin "baserom.gba", 0xEE0C96, 0xE7
    .global gDataPtr_08EE0D7D
gDataPtr_08EE0D7D:
    .incbin "baserom.gba", 0xEE0D7D, 0xFB
    .global gDataPtr_08EE0E78
gDataPtr_08EE0E78:
    .incbin "baserom.gba", 0xEE0E78, 0x4
    .global gDataPtr_08EE0E7C
gDataPtr_08EE0E7C:
    .incbin "baserom.gba", 0xEE0E7C, 0x4
    .global gDataPtr_08EE0E80
gDataPtr_08EE0E80:
    .incbin "baserom.gba", 0xEE0E80, 0x7
    .global gDataPtr_08EE0E87
gDataPtr_08EE0E87:
    .incbin "baserom.gba", 0xEE0E87, 0x7
    .global gDataPtr_08EE0E8E
gDataPtr_08EE0E8E:
    .incbin "baserom.gba", 0xEE0E8E, 0x10
    .global gDataPtr_08EE0E9E
gDataPtr_08EE0E9E:
    .incbin "baserom.gba", 0xEE0E9E, 0x4
    .global gDataPtr_08EE0EA2
gDataPtr_08EE0EA2:
    .incbin "baserom.gba", 0xEE0EA2, 0x201
    .global gDataPtr_08EE10A3
gDataPtr_08EE10A3:
    .incbin "baserom.gba", 0xEE10A3, 0x184
    .global gDataPtr_08EE1227
gDataPtr_08EE1227:
    .incbin "baserom.gba", 0xEE1227, 0x273
    .global gDataPtr_08EE149A
gDataPtr_08EE149A:
    .incbin "baserom.gba", 0xEE149A, 0x105
    .global gDataPtr_08EE159F
gDataPtr_08EE159F:
    .incbin "baserom.gba", 0xEE159F, 0x17F
    .global gDataPtr_08EE171E
gDataPtr_08EE171E:
    .incbin "baserom.gba", 0xEE171E, 0x4
    .global gDataPtr_08EE1722
gDataPtr_08EE1722:
    .incbin "baserom.gba", 0xEE1722, 0x4
    .global gDataPtr_08EE1726
gDataPtr_08EE1726:
    .incbin "baserom.gba", 0xEE1726, 0x7
    .global gDataPtr_08EE172D
gDataPtr_08EE172D:
    .incbin "baserom.gba", 0xEE172D, 0x7
    .global gDataPtr_08EE1734
gDataPtr_08EE1734:
    .incbin "baserom.gba", 0xEE1734, 0x10
    .global gDataPtr_08EE1744
gDataPtr_08EE1744:
    .incbin "baserom.gba", 0xEE1744, 0x4
    .global gDataPtr_08EE1748
gDataPtr_08EE1748:
    .incbin "baserom.gba", 0xEE1748, 0x149
    .global gDataPtr_08EE1891
gDataPtr_08EE1891:
    .incbin "baserom.gba", 0xEE1891, 0xB6
    .global gDataPtr_08EE1947
gDataPtr_08EE1947:
    .incbin "baserom.gba", 0xEE1947, 0x14D
    .global gDataPtr_08EE1A94
gDataPtr_08EE1A94:
    .incbin "baserom.gba", 0xEE1A94, 0x181
    .global gDataPtr_08EE1C15
gDataPtr_08EE1C15:
    .incbin "baserom.gba", 0xEE1C15, 0x6A
    .global gDataPtr_08EE1C7F
gDataPtr_08EE1C7F:
    .incbin "baserom.gba", 0xEE1C7F, 0x4
    .global gDataPtr_08EE1C83
gDataPtr_08EE1C83:
    .incbin "baserom.gba", 0xEE1C83, 0x4
    .global gDataPtr_08EE1C87
gDataPtr_08EE1C87:
    .incbin "baserom.gba", 0xEE1C87, 0x7
    .global gDataPtr_08EE1C8E
gDataPtr_08EE1C8E:
    .incbin "baserom.gba", 0xEE1C8E, 0x7
    .global gDataPtr_08EE1C95
gDataPtr_08EE1C95:
    .incbin "baserom.gba", 0xEE1C95, 0x10
    .global gDataPtr_08EE1CA5
gDataPtr_08EE1CA5:
    .incbin "baserom.gba", 0xEE1CA5, 0x4
    .global gDataPtr_08EE1CA9
gDataPtr_08EE1CA9:
    .incbin "baserom.gba", 0xEE1CA9, 0x323
    .global gDataPtr_08EE1FCC
gDataPtr_08EE1FCC:
    .incbin "baserom.gba", 0xEE1FCC, 0x27E
    .global gDataPtr_08EE224A
gDataPtr_08EE224A:
    .incbin "baserom.gba", 0xEE224A, 0x284
    .global gDataPtr_08EE24CE
gDataPtr_08EE24CE:
    .incbin "baserom.gba", 0xEE24CE, 0x1A8
    .global gDataPtr_08EE2676
gDataPtr_08EE2676:
    .incbin "baserom.gba", 0xEE2676, 0x1AA
    .global gDataPtr_08EE2820
gDataPtr_08EE2820:
    .incbin "baserom.gba", 0xEE2820, 0x4
    .global gDataPtr_08EE2824
gDataPtr_08EE2824:
    .incbin "baserom.gba", 0xEE2824, 0x4
    .global gDataPtr_08EE2828
gDataPtr_08EE2828:
    .incbin "baserom.gba", 0xEE2828, 0x7
    .global gDataPtr_08EE282F
gDataPtr_08EE282F:
    .incbin "baserom.gba", 0xEE282F, 0x7
    .global gDataPtr_08EE2836
gDataPtr_08EE2836:
    .incbin "baserom.gba", 0xEE2836, 0x10
    .global gDataPtr_08EE2846
gDataPtr_08EE2846:
    .incbin "baserom.gba", 0xEE2846, 0x4
    .global gDataPtr_08EE284A
gDataPtr_08EE284A:
    .incbin "baserom.gba", 0xEE284A, 0x262
    .global gDataPtr_08EE2AAC
gDataPtr_08EE2AAC:
    .incbin "baserom.gba", 0xEE2AAC, 0x18E
    .global gDataPtr_08EE2C3A
gDataPtr_08EE2C3A:
    .incbin "baserom.gba", 0xEE2C3A, 0xFD
    .global gDataPtr_08EE2D37
gDataPtr_08EE2D37:
    .incbin "baserom.gba", 0xEE2D37, 0x179
    .global gDataPtr_08EE2EB0
gDataPtr_08EE2EB0:
    .incbin "baserom.gba", 0xEE2EB0, 0x161
    .global gDataPtr_08EE3011
gDataPtr_08EE3011:
    .incbin "baserom.gba", 0xEE3011, 0x4
    .global gDataPtr_08EE3015
gDataPtr_08EE3015:
    .incbin "baserom.gba", 0xEE3015, 0x4
    .global gDataPtr_08EE3019
gDataPtr_08EE3019:
    .incbin "baserom.gba", 0xEE3019, 0x7
    .global gDataPtr_08EE3020
gDataPtr_08EE3020:
    .incbin "baserom.gba", 0xEE3020, 0x7
    .global gDataPtr_08EE3027
gDataPtr_08EE3027:
    .incbin "baserom.gba", 0xEE3027, 0x10
    .global gDataPtr_08EE3037
gDataPtr_08EE3037:
    .incbin "baserom.gba", 0xEE3037, 0x4
    .global gDataPtr_08EE303B
gDataPtr_08EE303B:
    .incbin "baserom.gba", 0xEE303B, 0xA5
    .global gDataPtr_08EE30E0
gDataPtr_08EE30E0:
    .incbin "baserom.gba", 0xEE30E0, 0x1F2
    .global gDataPtr_08EE32D2
gDataPtr_08EE32D2:
    .incbin "baserom.gba", 0xEE32D2, 0x1C5
    .global gDataPtr_08EE3497
gDataPtr_08EE3497:
    .incbin "baserom.gba", 0xEE3497, 0x128
    .global gDataPtr_08EE35BF
gDataPtr_08EE35BF:
    .incbin "baserom.gba", 0xEE35BF, 0x56F
    .global gDataPtr_08EE3B2E
gDataPtr_08EE3B2E:
    .incbin "baserom.gba", 0xEE3B2E, 0x4
    .global gDataPtr_08EE3B32
gDataPtr_08EE3B32:
    .incbin "baserom.gba", 0xEE3B32, 0x4
    .global gDataPtr_08EE3B36
gDataPtr_08EE3B36:
    .incbin "baserom.gba", 0xEE3B36, 0xA
    .global gDataPtr_08EE3B40
gDataPtr_08EE3B40:
    .incbin "baserom.gba", 0xEE3B40, 0xA
    .global gDataPtr_08EE3B4A
gDataPtr_08EE3B4A:
    .incbin "baserom.gba", 0xEE3B4A, 0xA
    .global gDataPtr_08EE3B54
gDataPtr_08EE3B54:
    .incbin "baserom.gba", 0xEE3B54, 0xA
    .global gDataPtr_08EE3B5E
gDataPtr_08EE3B5E:
    .incbin "baserom.gba", 0xEE3B5E, 0xA
    .global gDataPtr_08EE3B68
gDataPtr_08EE3B68:
    .incbin "baserom.gba", 0xEE3B68, 0xA
    .global gDataPtr_08EE3B72
gDataPtr_08EE3B72:
    .incbin "baserom.gba", 0xEE3B72, 0x16
    .global gDataPtr_08EE3B88
gDataPtr_08EE3B88:
    .incbin "baserom.gba", 0xEE3B88, 0x4
    .global gDataPtr_08EE3B8C
gDataPtr_08EE3B8C:
    .incbin "baserom.gba", 0xEE3B8C, 0x9D
    .global gDataPtr_08EE3C29
gDataPtr_08EE3C29:
    .incbin "baserom.gba", 0xEE3C29, 0x4
    .global gDataPtr_08EE3C2D
gDataPtr_08EE3C2D:
    .incbin "baserom.gba", 0xEE3C2D, 0x5A
    .global gDataPtr_08EE3C87
gDataPtr_08EE3C87:
    .incbin "baserom.gba", 0xEE3C87, 0x1
    .global gDataPtr_08EE3C88
gDataPtr_08EE3C88:
    .incbin "baserom.gba", 0xEE3C88, 0x10
    .global gDataPtr_08EE3C98
gDataPtr_08EE3C98:
    .incbin "baserom.gba", 0xEE3C98, 0xC
    .global gDataPtr_08EE3CA4
gDataPtr_08EE3CA4:
    .4byte gDataPtr_08EE0778
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE3CB0
gDataPtr_08EE3CB0:
    .4byte gDataPtr_08EE0836
    .4byte gDataPtr_08EE3CD4
    .4byte gDataPtr_08EE3D28
    .global gDataPtr_08EE3CBC
gDataPtr_08EE3CBC:
    .4byte gDataPtr_08EE083A
    .4byte gDataPtr_08EE3CB0
    .4byte gNullScript
    .global gDataPtr_08EE3CC8
gDataPtr_08EE3CC8:
    .4byte gDataPtr_08EE0841
    .4byte gDataPtr_08EE3CB0
    .4byte gNullScript
    .global gDataPtr_08EE3CD4
gDataPtr_08EE3CD4:
    .4byte gDataPtr_08EE0848
    .4byte gDataPtr_08EE3CE0
    .4byte gDataPtr_08EE3D10
    .global gDataPtr_08EE3CE0
gDataPtr_08EE3CE0:
    .4byte gDataPtr_08EE0858
    .4byte gDataPtr_08EE3CEC
    .4byte gDataPtr_08EE3CF8
    .global gDataPtr_08EE3CEC
gDataPtr_08EE3CEC:
    .4byte gDataPtr_08EE085C
    .4byte gDataPtr_08EE3D04
    .4byte gDataPtr_08EE401C
    .global gDataPtr_08EE3CF8
gDataPtr_08EE3CF8:
    .4byte gDataPtr_08EE09F3
    .4byte gDataPtr_08EE3D04
    .4byte gDataPtr_08EE401C
    .global gDataPtr_08EE3D04
gDataPtr_08EE3D04:
    .4byte gDataPtr_08EE0BC8
    .4byte gDataPtr_08EE3FC8
    .4byte gNullScript
    .global gDataPtr_08EE3D10
gDataPtr_08EE3D10:
    .4byte gDataPtr_08EE0C96
    .4byte gDataPtr_08EE3D1C
    .4byte gDataPtr_08EE401C
    .global gDataPtr_08EE3D1C
gDataPtr_08EE3D1C:
    .4byte gDataPtr_08EE0D7D
    .4byte gDataPtr_08EE3D28
    .4byte gNullScript
    .global gDataPtr_08EE3D28
gDataPtr_08EE3D28:
    .4byte gDataPtr_08EE0E78
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE3D34
gDataPtr_08EE3D34:
    .4byte gDataPtr_08EE0E7C
    .4byte gDataPtr_08EE3D58
    .4byte gDataPtr_08EE3DAC
    .global gDataPtr_08EE3D40
gDataPtr_08EE3D40:
    .4byte gDataPtr_08EE0E80
    .4byte gDataPtr_08EE3D34
    .4byte gNullScript
    .global gDataPtr_08EE3D4C
gDataPtr_08EE3D4C:
    .4byte gDataPtr_08EE0E87
    .4byte gDataPtr_08EE3D34
    .4byte gNullScript
    .global gDataPtr_08EE3D58
gDataPtr_08EE3D58:
    .4byte gDataPtr_08EE0E8E
    .4byte gDataPtr_08EE3D64
    .4byte gDataPtr_08EE3D94
    .global gDataPtr_08EE3D64
gDataPtr_08EE3D64:
    .4byte gDataPtr_08EE0E9E
    .4byte gDataPtr_08EE3D70
    .4byte gDataPtr_08EE3D7C
    .global gDataPtr_08EE3D70
gDataPtr_08EE3D70:
    .4byte gDataPtr_08EE0EA2
    .4byte gDataPtr_08EE3D88
    .4byte gDataPtr_08EE401C
    .global gDataPtr_08EE3D7C
gDataPtr_08EE3D7C:
    .4byte gDataPtr_08EE10A3
    .4byte gDataPtr_08EE3D88
    .4byte gDataPtr_08EE401C
    .global gDataPtr_08EE3D88
gDataPtr_08EE3D88:
    .4byte gDataPtr_08EE1227
    .4byte gDataPtr_08EE3FD4
    .4byte gNullScript
    .global gDataPtr_08EE3D94
gDataPtr_08EE3D94:
    .4byte gDataPtr_08EE149A
    .4byte gDataPtr_08EE3DA0
    .4byte gDataPtr_08EE401C
    .global gDataPtr_08EE3DA0
gDataPtr_08EE3DA0:
    .4byte gDataPtr_08EE159F
    .4byte gDataPtr_08EE3DAC
    .4byte gNullScript
    .global gDataPtr_08EE3DAC
gDataPtr_08EE3DAC:
    .4byte gDataPtr_08EE171E
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE3DB8
gDataPtr_08EE3DB8:
    .4byte gDataPtr_08EE1722
    .4byte gDataPtr_08EE3DDC
    .4byte gDataPtr_08EE3E30
    .global gDataPtr_08EE3DC4
gDataPtr_08EE3DC4:
    .4byte gDataPtr_08EE1726
    .4byte gDataPtr_08EE3DB8
    .4byte gNullScript
    .global gDataPtr_08EE3DD0
gDataPtr_08EE3DD0:
    .4byte gDataPtr_08EE172D
    .4byte gDataPtr_08EE3DB8
    .4byte gNullScript
    .global gDataPtr_08EE3DDC
gDataPtr_08EE3DDC:
    .4byte gDataPtr_08EE1734
    .4byte gDataPtr_08EE3DE8
    .4byte gDataPtr_08EE3E18
    .global gDataPtr_08EE3DE8
gDataPtr_08EE3DE8:
    .4byte gDataPtr_08EE1744
    .4byte gDataPtr_08EE3DF4
    .4byte gDataPtr_08EE3E00
    .global gDataPtr_08EE3DF4
gDataPtr_08EE3DF4:
    .4byte gDataPtr_08EE1748
    .4byte gDataPtr_08EE3E0C
    .4byte gDataPtr_08EE401C
    .global gDataPtr_08EE3E00
gDataPtr_08EE3E00:
    .4byte gDataPtr_08EE1891
    .4byte gDataPtr_08EE3E0C
    .4byte gDataPtr_08EE401C
    .global gDataPtr_08EE3E0C
gDataPtr_08EE3E0C:
    .4byte gDataPtr_08EE1947
    .4byte gDataPtr_08EE3FE0
    .4byte gNullScript
    .global gDataPtr_08EE3E18
gDataPtr_08EE3E18:
    .4byte gDataPtr_08EE1A94
    .4byte gDataPtr_08EE3E24
    .4byte gDataPtr_08EE401C
    .global gDataPtr_08EE3E24
gDataPtr_08EE3E24:
    .4byte gDataPtr_08EE1C15
    .4byte gDataPtr_08EE3E30
    .4byte gNullScript
    .global gDataPtr_08EE3E30
gDataPtr_08EE3E30:
    .4byte gDataPtr_08EE1C7F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE3E3C
gDataPtr_08EE3E3C:
    .4byte gDataPtr_08EE1C83
    .4byte gDataPtr_08EE3E60
    .4byte gDataPtr_08EE3EB4
    .global gDataPtr_08EE3E48
gDataPtr_08EE3E48:
    .4byte gDataPtr_08EE1C87
    .4byte gDataPtr_08EE3E3C
    .4byte gNullScript
    .global gDataPtr_08EE3E54
gDataPtr_08EE3E54:
    .4byte gDataPtr_08EE1C8E
    .4byte gDataPtr_08EE3E3C
    .4byte gNullScript
    .global gDataPtr_08EE3E60
gDataPtr_08EE3E60:
    .4byte gDataPtr_08EE1C95
    .4byte gDataPtr_08EE3E6C
    .4byte gDataPtr_08EE3E9C
    .global gDataPtr_08EE3E6C
gDataPtr_08EE3E6C:
    .4byte gDataPtr_08EE1CA5
    .4byte gDataPtr_08EE3E78
    .4byte gDataPtr_08EE3E84
    .global gDataPtr_08EE3E78
gDataPtr_08EE3E78:
    .4byte gDataPtr_08EE1CA9
    .4byte gDataPtr_08EE3E90
    .4byte gDataPtr_08EE401C
    .global gDataPtr_08EE3E84
gDataPtr_08EE3E84:
    .4byte gDataPtr_08EE1FCC
    .4byte gDataPtr_08EE3E90
    .4byte gDataPtr_08EE401C
    .global gDataPtr_08EE3E90
gDataPtr_08EE3E90:
    .4byte gDataPtr_08EE224A
    .4byte gDataPtr_08EE3FEC
    .4byte gNullScript
    .global gDataPtr_08EE3E9C
gDataPtr_08EE3E9C:
    .4byte gDataPtr_08EE24CE
    .4byte gDataPtr_08EE3EA8
    .4byte gDataPtr_08EE401C
    .global gDataPtr_08EE3EA8
gDataPtr_08EE3EA8:
    .4byte gDataPtr_08EE2676
    .4byte gDataPtr_08EE3EB4
    .4byte gNullScript
    .global gDataPtr_08EE3EB4
gDataPtr_08EE3EB4:
    .4byte gDataPtr_08EE2820
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE3EC0
gDataPtr_08EE3EC0:
    .4byte gDataPtr_08EE2824
    .4byte gDataPtr_08EE3EE4
    .4byte gDataPtr_08EE3F38
    .global gDataPtr_08EE3ECC
gDataPtr_08EE3ECC:
    .4byte gDataPtr_08EE2828
    .4byte gDataPtr_08EE3EC0
    .4byte gNullScript
    .global gDataPtr_08EE3ED8
gDataPtr_08EE3ED8:
    .4byte gDataPtr_08EE282F
    .4byte gDataPtr_08EE3EC0
    .4byte gNullScript
    .global gDataPtr_08EE3EE4
gDataPtr_08EE3EE4:
    .4byte gDataPtr_08EE2836
    .4byte gDataPtr_08EE3EF0
    .4byte gDataPtr_08EE3F20
    .global gDataPtr_08EE3EF0
gDataPtr_08EE3EF0:
    .4byte gDataPtr_08EE2846
    .4byte gDataPtr_08EE3EFC
    .4byte gDataPtr_08EE3F08
    .global gDataPtr_08EE3EFC
gDataPtr_08EE3EFC:
    .4byte gDataPtr_08EE284A
    .4byte gDataPtr_08EE3F14
    .4byte gDataPtr_08EE401C
    .global gDataPtr_08EE3F08
gDataPtr_08EE3F08:
    .4byte gDataPtr_08EE2AAC
    .4byte gDataPtr_08EE3F14
    .4byte gDataPtr_08EE401C
    .global gDataPtr_08EE3F14
gDataPtr_08EE3F14:
    .4byte gDataPtr_08EE2C3A
    .4byte gDataPtr_08EE3FF8
    .4byte gNullScript
    .global gDataPtr_08EE3F20
gDataPtr_08EE3F20:
    .4byte gDataPtr_08EE2D37
    .4byte gDataPtr_08EE3F2C
    .4byte gDataPtr_08EE401C
    .global gDataPtr_08EE3F2C
gDataPtr_08EE3F2C:
    .4byte gDataPtr_08EE2EB0
    .4byte gDataPtr_08EE3F38
    .4byte gNullScript
    .global gDataPtr_08EE3F38
gDataPtr_08EE3F38:
    .4byte gDataPtr_08EE3011
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE3F44
gDataPtr_08EE3F44:
    .4byte gDataPtr_08EE3015
    .4byte gDataPtr_08EE3F68
    .4byte gDataPtr_08EE3FBC
    .global gDataPtr_08EE3F50
gDataPtr_08EE3F50:
    .4byte gDataPtr_08EE3019
    .4byte gDataPtr_08EE3F44
    .4byte gNullScript
    .global gDataPtr_08EE3F5C
gDataPtr_08EE3F5C:
    .4byte gDataPtr_08EE3020
    .4byte gDataPtr_08EE3F44
    .4byte gNullScript
    .global gDataPtr_08EE3F68
gDataPtr_08EE3F68:
    .4byte gDataPtr_08EE3027
    .4byte gDataPtr_08EE3F74
    .4byte gDataPtr_08EE3FA4
    .global gDataPtr_08EE3F74
gDataPtr_08EE3F74:
    .4byte gDataPtr_08EE3037
    .4byte gDataPtr_08EE3F80
    .4byte gDataPtr_08EE3F8C
    .global gDataPtr_08EE3F80
gDataPtr_08EE3F80:
    .4byte gDataPtr_08EE303B
    .4byte gDataPtr_08EE3F98
    .4byte gDataPtr_08EE401C
    .global gDataPtr_08EE3F8C
gDataPtr_08EE3F8C:
    .4byte gDataPtr_08EE30E0
    .4byte gDataPtr_08EE3F98
    .4byte gDataPtr_08EE401C
    .global gDataPtr_08EE3F98
gDataPtr_08EE3F98:
    .4byte gDataPtr_08EE32D2
    .4byte gDataPtr_08EE4004
    .4byte gNullScript
    .global gDataPtr_08EE3FA4
gDataPtr_08EE3FA4:
    .4byte gDataPtr_08EE3497
    .4byte gDataPtr_08EE3FB0
    .4byte gDataPtr_08EE401C
    .global gDataPtr_08EE3FB0
gDataPtr_08EE3FB0:
    .4byte gDataPtr_08EE35BF
    .4byte gDataPtr_08EE3FBC
    .4byte gNullScript
    .global gDataPtr_08EE3FBC
gDataPtr_08EE3FBC:
    .4byte gDataPtr_08EE3B2E
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE3FC8
gDataPtr_08EE3FC8:
    .4byte gDataPtr_08EE3B32
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE3FD4
gDataPtr_08EE3FD4:
    .4byte gDataPtr_08EE3B36
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE3FE0
gDataPtr_08EE3FE0:
    .4byte gDataPtr_08EE3B40
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE3FEC
gDataPtr_08EE3FEC:
    .4byte gDataPtr_08EE3B4A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE3FF8
gDataPtr_08EE3FF8:
    .4byte gDataPtr_08EE3B54
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE4004
gDataPtr_08EE4004:
    .4byte gDataPtr_08EE3B5E
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE4010
gDataPtr_08EE4010:
    .4byte gDataPtr_08EE3B68
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE401C
gDataPtr_08EE401C:
    .4byte gDataPtr_08EE3B72
    .4byte gDataPtr_08F0404C
    .4byte gNullScript
    .global gDataPtr_08EE4028
gDataPtr_08EE4028:
    .4byte gDataPtr_08EE3B88
    .4byte gDataPtr_08EE4034
    .4byte gDataPtr_08EE4040
    .global gDataPtr_08EE4034
gDataPtr_08EE4034:
    .4byte gDataPtr_08EE3B8C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE4040
gDataPtr_08EE4040:
    .4byte gDataPtr_08EE3C29
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE404C
gDataPtr_08EE404C:
    .4byte gDataPtr_08EE3C2D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE4058
gDataPtr_08EE4058:
    .4byte gDataPtr_08EE3C87
    .4byte gDataPtr_08EE4064
    .4byte gNullScript
    .global gDataPtr_08EE4064
gDataPtr_08EE4064:
    .4byte gDataPtr_08EE3C88
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE4070
gDataPtr_08EE4070:
    .incbin "baserom.gba", 0xEE4070, 0x4
    .global gDataPtr_08EE4074
gDataPtr_08EE4074:
    .incbin "baserom.gba", 0xEE4074, 0x481
    .global gDataPtr_08EE44F5
gDataPtr_08EE44F5:
    .incbin "baserom.gba", 0xEE44F5, 0x1C14
    .global gDataPtr_08EE6109
gDataPtr_08EE6109:
    .incbin "baserom.gba", 0xEE6109, 0x10B
    .global gDataPtr_08EE6214
gDataPtr_08EE6214:
    .incbin "baserom.gba", 0xEE6214, 0x8C
    .global gDataPtr_08EE62A0
gDataPtr_08EE62A0:
    .4byte gDataPtr_08EE4070
    .4byte gDataPtr_08EE62AC
    .4byte gDataPtr_08EE62D0
    .global gDataPtr_08EE62AC
gDataPtr_08EE62AC:
    .4byte gDataPtr_08EE4074
    .4byte gDataPtr_08EE62B8
    .4byte gDataPtr_08EE62C4
    .global gDataPtr_08EE62B8
gDataPtr_08EE62B8:
    .4byte gDataPtr_08EE44F5
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE62C4
gDataPtr_08EE62C4:
    .4byte gDataPtr_08EE6109
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE62D0
gDataPtr_08EE62D0:
    .4byte gDataPtr_08EE6214
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE62DC
gDataPtr_08EE62DC:
    .incbin "baserom.gba", 0xEE62DC, 0xC
    .global gDataPtr_08EE62E8
gDataPtr_08EE62E8:
    .4byte gDataPtr_08EE62DC
    .4byte gDataPtr_08F04058
    .4byte gNullScript
    .global gDataPtr_08EE62F4
gDataPtr_08EE62F4:
    .incbin "baserom.gba", 0xEE62F4, 0x1409
    .global gDataPtr_08EE76FD
gDataPtr_08EE76FD:
    .incbin "baserom.gba", 0xEE76FD, 0x801
    .global gDataPtr_08EE7EFE
gDataPtr_08EE7EFE:
    .incbin "baserom.gba", 0xEE7EFE, 0x2F3
    .global gDataPtr_08EE81F1
gDataPtr_08EE81F1:
    .incbin "baserom.gba", 0xEE81F1, 0xD7F
    .global gDataPtr_08EE8F70
gDataPtr_08EE8F70:
    .incbin "baserom.gba", 0xEE8F70, 0xA34
    .global gDataPtr_08EE99A4
gDataPtr_08EE99A4:
    .incbin "baserom.gba", 0xEE99A4, 0x9B
    .global gDataPtr_08EE9A3F
gDataPtr_08EE9A3F:
    .incbin "baserom.gba", 0xEE9A3F, 0x2B
    .global gDataPtr_08EE9A6A
gDataPtr_08EE9A6A:
    .incbin "baserom.gba", 0xEE9A6A, 0x1AB
    .global gDataPtr_08EE9C15
gDataPtr_08EE9C15:
    .incbin "baserom.gba", 0xEE9C15, 0x1
    .global gDataPtr_08EE9C16
gDataPtr_08EE9C16:
    .incbin "baserom.gba", 0xEE9C16, 0xE
    .global gDataPtr_08EE9C24
gDataPtr_08EE9C24:
    .4byte gDataPtr_08EE62F4
    .4byte gDataPtr_08EE9C30
    .4byte gDataPtr_08EE9C3C
    .global gDataPtr_08EE9C30
gDataPtr_08EE9C30:
    .4byte gDataPtr_08EE76FD
    .4byte gDataPtr_08EE9C48
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EE9C3C
gDataPtr_08EE9C3C:
    .4byte gDataPtr_08EE7EFE
    .4byte gDataPtr_08EE9C30
    .4byte gDataPtr_08EE9C3C
    .global gDataPtr_08EE9C48
gDataPtr_08EE9C48:
    .4byte gDataPtr_08EE81F1
    .4byte gDataPtr_08EE9C54
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EE9C54
gDataPtr_08EE9C54:
    .4byte gDataPtr_08EE8F70
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE9C60
gDataPtr_08EE9C60:
    .4byte gDataPtr_08EE99A4
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE9C6C
gDataPtr_08EE9C6C:
    .4byte gDataPtr_08EE9A3F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE9C78
gDataPtr_08EE9C78:
    .4byte gDataPtr_08EE9A6A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE9C84
gDataPtr_08EE9C84:
    .4byte gDataPtr_08EE9C15
    .4byte gDataPtr_08EE9C90
    .4byte gNullScript
    .global gDataPtr_08EE9C90
gDataPtr_08EE9C90:
    .4byte gDataPtr_08EE9C16
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EE9C9C
gDataPtr_08EE9C9C:
    .incbin "baserom.gba", 0xEE9C9C, 0x17C9
    .global gDataPtr_08EEB465
gDataPtr_08EEB465:
    .incbin "baserom.gba", 0xEEB465, 0x4
    .global gDataPtr_08EEB469
gDataPtr_08EEB469:
    .incbin "baserom.gba", 0xEEB469, 0x1D
    .global gDataPtr_08EEB486
gDataPtr_08EEB486:
    .incbin "baserom.gba", 0xEEB486, 0x1D
    .global gDataPtr_08EEB4A3
gDataPtr_08EEB4A3:
    .incbin "baserom.gba", 0xEEB4A3, 0x106A
    .global gDataPtr_08EEC50D
gDataPtr_08EEC50D:
    .incbin "baserom.gba", 0xEEC50D, 0x8
    .global gDataPtr_08EEC515
gDataPtr_08EEC515:
    .incbin "baserom.gba", 0xEEC515, 0x8
    .global gDataPtr_08EEC51D
gDataPtr_08EEC51D:
    .incbin "baserom.gba", 0xEEC51D, 0x1A71
    .global gDataPtr_08EEDF8E
gDataPtr_08EEDF8E:
    .incbin "baserom.gba", 0xEEDF8E, 0x116C
    .global gDataPtr_08EEF0FA
gDataPtr_08EEF0FA:
    .incbin "baserom.gba", 0xEEF0FA, 0x8
    .global gDataPtr_08EEF102
gDataPtr_08EEF102:
    .incbin "baserom.gba", 0xEEF102, 0x8
    .global gDataPtr_08EEF10A
gDataPtr_08EEF10A:
    .incbin "baserom.gba", 0xEEF10A, 0x196
    .global gDataPtr_08EEF2A0
gDataPtr_08EEF2A0:
    .incbin "baserom.gba", 0xEEF2A0, 0x392
    .global gDataPtr_08EEF632
gDataPtr_08EEF632:
    .incbin "baserom.gba", 0xEEF632, 0xD
    .global gDataPtr_08EEF63F
gDataPtr_08EEF63F:
    .incbin "baserom.gba", 0xEEF63F, 0x97D
    .global gDataPtr_08EEFFBC
gDataPtr_08EEFFBC:
    .incbin "baserom.gba", 0xEEFFBC, 0x518
    .global gDataPtr_08EF04D4
gDataPtr_08EF04D4:
    .4byte gDataPtr_08EE9C9C
    .4byte gDataPtr_08EF04E0
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EF04E0
gDataPtr_08EF04E0:
    .4byte gDataPtr_08EEB465
    .4byte gDataPtr_08EF04EC
    .4byte gDataPtr_08EF04F8
    .global gDataPtr_08EF04EC
gDataPtr_08EF04EC:
    .4byte gDataPtr_08EEB469
    .4byte gDataPtr_08EF0504
    .4byte gNullScript
    .global gDataPtr_08EF04F8
gDataPtr_08EF04F8:
    .4byte gDataPtr_08EEB486
    .4byte gDataPtr_08EF0504
    .4byte gNullScript
    .global gDataPtr_08EF0504
gDataPtr_08EF0504:
    .4byte gDataPtr_08EEB4A3
    .4byte gDataPtr_08EF0510
    .4byte gDataPtr_08EF051C
    .global gDataPtr_08EF0510
gDataPtr_08EF0510:
    .4byte gDataPtr_08EEC50D
    .4byte gDataPtr_08EF0528
    .4byte gNullScript
    .global gDataPtr_08EF051C
gDataPtr_08EF051C:
    .4byte gDataPtr_08EEC515
    .4byte gDataPtr_08EF0528
    .4byte gNullScript
    .global gDataPtr_08EF0528
gDataPtr_08EF0528:
    .4byte gDataPtr_08EEC51D
    .4byte gDataPtr_08EF0534
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EF0534
gDataPtr_08EF0534:
    .4byte gDataPtr_08EEDF8E
    .4byte gDataPtr_08EF0540
    .4byte gDataPtr_08EF054C
    .global gDataPtr_08EF0540
gDataPtr_08EF0540:
    .4byte gDataPtr_08EEF0FA
    .4byte gDataPtr_08EF0558
    .4byte gNullScript
    .global gDataPtr_08EF054C
gDataPtr_08EF054C:
    .4byte gDataPtr_08EEF102
    .4byte gDataPtr_08EF0558
    .4byte gNullScript
    .global gDataPtr_08EF0558
gDataPtr_08EF0558:
    .4byte gDataPtr_08EEF10A
    .4byte gDataPtr_08EF0564
    .4byte gNullScript
    .global gDataPtr_08EF0564
gDataPtr_08EF0564:
    .4byte gDataPtr_08EEF2A0
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EF0570
gDataPtr_08EF0570:
    .4byte gDataPtr_08EEF632
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EF057C
gDataPtr_08EF057C:
    .4byte gDataPtr_08EEF63F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EF0588
gDataPtr_08EF0588:
    .4byte gDataPtr_08EEFFBC
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EF0594
gDataPtr_08EF0594:
    .incbin "baserom.gba", 0xEF0594, 0x17A
    .global gDataPtr_08EF070E
gDataPtr_08EF070E:
    .incbin "baserom.gba", 0xEF070E, 0x240
    .global gDataPtr_08EF094E
gDataPtr_08EF094E:
    .incbin "baserom.gba", 0xEF094E, 0x161
    .global gDataPtr_08EF0AAF
gDataPtr_08EF0AAF:
    .incbin "baserom.gba", 0xEF0AAF, 0x181
    .global gDataPtr_08EF0C30
gDataPtr_08EF0C30:
    .incbin "baserom.gba", 0xEF0C30, 0x1CA
    .global gDataPtr_08EF0DFA
gDataPtr_08EF0DFA:
    .incbin "baserom.gba", 0xEF0DFA, 0x247
    .global gDataPtr_08EF1041
gDataPtr_08EF1041:
    .incbin "baserom.gba", 0xEF1041, 0x129
    .global gDataPtr_08EF116A
gDataPtr_08EF116A:
    .incbin "baserom.gba", 0xEF116A, 0x117
    .global gDataPtr_08EF1281
gDataPtr_08EF1281:
    .incbin "baserom.gba", 0xEF1281, 0x117
    .global gDataPtr_08EF1398
gDataPtr_08EF1398:
    .incbin "baserom.gba", 0xEF1398, 0x10B
    .global gDataPtr_08EF14A3
gDataPtr_08EF14A3:
    .incbin "baserom.gba", 0xEF14A3, 0x92
    .global gDataPtr_08EF1535
gDataPtr_08EF1535:
    .incbin "baserom.gba", 0xEF1535, 0x1B1
    .global gDataPtr_08EF16E6
gDataPtr_08EF16E6:
    .incbin "baserom.gba", 0xEF16E6, 0xB0
    .global gDataPtr_08EF1796
gDataPtr_08EF1796:
    .incbin "baserom.gba", 0xEF1796, 0xDA
    .global gDataPtr_08EF1870
gDataPtr_08EF1870:
    .incbin "baserom.gba", 0xEF1870, 0x175
    .global gDataPtr_08EF19E5
gDataPtr_08EF19E5:
    .incbin "baserom.gba", 0xEF19E5, 0x219
    .global gDataPtr_08EF1BFE
gDataPtr_08EF1BFE:
    .incbin "baserom.gba", 0xEF1BFE, 0x1A8
    .global gDataPtr_08EF1DA6
gDataPtr_08EF1DA6:
    .incbin "baserom.gba", 0xEF1DA6, 0x21E
    .global gDataPtr_08EF1FC4
gDataPtr_08EF1FC4:
    .incbin "baserom.gba", 0xEF1FC4, 0x292
    .global gDataPtr_08EF2256
gDataPtr_08EF2256:
    .incbin "baserom.gba", 0xEF2256, 0x29F
    .global gDataPtr_08EF24F5
gDataPtr_08EF24F5:
    .incbin "baserom.gba", 0xEF24F5, 0x227
    .global gDataPtr_08EF271C
gDataPtr_08EF271C:
    .incbin "baserom.gba", 0xEF271C, 0x12C
    .global gDataPtr_08EF2848
gDataPtr_08EF2848:
    .incbin "baserom.gba", 0xEF2848, 0x188
    .global gDataPtr_08EF29D0
gDataPtr_08EF29D0:
    .incbin "baserom.gba", 0xEF29D0, 0x118
    .global gDataPtr_08EF2AE8
gDataPtr_08EF2AE8:
    .incbin "baserom.gba", 0xEF2AE8, 0x1C4
    .global gDataPtr_08EF2CAC
gDataPtr_08EF2CAC:
    .incbin "baserom.gba", 0xEF2CAC, 0x1DE
    .global gDataPtr_08EF2E8A
gDataPtr_08EF2E8A:
    .incbin "baserom.gba", 0xEF2E8A, 0xFA
    .global gDataPtr_08EF2F84
gDataPtr_08EF2F84:
    .4byte gDataPtr_08EF0594
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EF2F90
gDataPtr_08EF2F90:
    .4byte gDataPtr_08EF070E
    .4byte gDataPtr_08EF2F9C
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EF2F9C
gDataPtr_08EF2F9C:
    .4byte gDataPtr_08EF094E
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EF2FA8
gDataPtr_08EF2FA8:
    .4byte gDataPtr_08EF0AAF
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EF2FB4
gDataPtr_08EF2FB4:
    .4byte gDataPtr_08EF0C30
    .4byte gDataPtr_08EF2FC0
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EF2FC0
gDataPtr_08EF2FC0:
    .4byte gDataPtr_08EF0DFA
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EF2FCC
gDataPtr_08EF2FCC:
    .4byte gDataPtr_08EF1041
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EF2FD8
gDataPtr_08EF2FD8:
    .4byte gDataPtr_08EF116A
    .4byte gDataPtr_08EF2FE4
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EF2FE4
gDataPtr_08EF2FE4:
    .4byte gDataPtr_08EF1281
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EF2FF0
gDataPtr_08EF2FF0:
    .4byte gDataPtr_08EF1398
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EF2FFC
gDataPtr_08EF2FFC:
    .4byte gDataPtr_08EF14A3
    .4byte gDataPtr_08EF3008
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EF3008
gDataPtr_08EF3008:
    .4byte gDataPtr_08EF1535
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EF3014
gDataPtr_08EF3014:
    .4byte gDataPtr_08EF16E6
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EF3020
gDataPtr_08EF3020:
    .4byte gDataPtr_08EF1796
    .4byte gDataPtr_08EF302C
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EF302C
gDataPtr_08EF302C:
    .4byte gDataPtr_08EF1870
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EF3038
gDataPtr_08EF3038:
    .4byte gDataPtr_08EF19E5
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EF3044
gDataPtr_08EF3044:
    .4byte gDataPtr_08EF1BFE
    .4byte gDataPtr_08EF3050
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EF3050
gDataPtr_08EF3050:
    .4byte gDataPtr_08EF1DA6
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EF305C
gDataPtr_08EF305C:
    .4byte gDataPtr_08EF1FC4
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EF3068
gDataPtr_08EF3068:
    .4byte gDataPtr_08EF2256
    .4byte gDataPtr_08EF3074
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EF3074
gDataPtr_08EF3074:
    .4byte gDataPtr_08EF24F5
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EF3080
gDataPtr_08EF3080:
    .4byte gDataPtr_08EF271C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EF308C
gDataPtr_08EF308C:
    .4byte gDataPtr_08EF2848
    .4byte gDataPtr_08EF3098
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EF3098
gDataPtr_08EF3098:
    .4byte gDataPtr_08EF29D0
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EF30A4
gDataPtr_08EF30A4:
    .4byte gDataPtr_08EF2AE8
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EF30B0
gDataPtr_08EF30B0:
    .4byte gDataPtr_08EF2CAC
    .4byte gDataPtr_08EF30BC
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EF30BC
gDataPtr_08EF30BC:
    .4byte gDataPtr_08EF2E8A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EF30C8
gDataPtr_08EF30C8:
    .incbin "baserom.gba", 0xEF30C8, 0x8B
    .global gDataPtr_08EF3153
gDataPtr_08EF3153:
    .incbin "baserom.gba", 0xEF3153, 0x14DA
    .global gDataPtr_08EF462D
gDataPtr_08EF462D:
    .incbin "baserom.gba", 0xEF462D, 0x6B8
    .global gDataPtr_08EF4CE5
gDataPtr_08EF4CE5:
    .incbin "baserom.gba", 0xEF4CE5, 0x3B3
    .global gDataPtr_08EF5098
gDataPtr_08EF5098:
    .incbin "baserom.gba", 0xEF5098, 0x2055
    .global gDataPtr_08EF70ED
gDataPtr_08EF70ED:
    .incbin "baserom.gba", 0xEF70ED, 0x239A
    .global gDataPtr_08EF9487
gDataPtr_08EF9487:
    .incbin "baserom.gba", 0xEF9487, 0xF2E
    .global gDataPtr_08EFA3B5
gDataPtr_08EFA3B5:
    .incbin "baserom.gba", 0xEFA3B5, 0xD5D
    .global gDataPtr_08EFB112
gDataPtr_08EFB112:
    .incbin "baserom.gba", 0xEFB112, 0x2DE
    .global gDataPtr_08EFB3F0
gDataPtr_08EFB3F0:
    .4byte gDataPtr_08EF30C8
    .4byte gDataPtr_08EFB3FC
    .4byte gNullScript
    .global gDataPtr_08EFB3FC
gDataPtr_08EFB3FC:
    .4byte gDataPtr_08EF3153
    .4byte gDataPtr_08EFB408
    .4byte gDataPtr_08EFB414
    .global gDataPtr_08EFB408
gDataPtr_08EFB408:
    .4byte gDataPtr_08EF462D
    .4byte gDataPtr_08EFB420
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EFB414
gDataPtr_08EFB414:
    .4byte gDataPtr_08EF4CE5
    .4byte gDataPtr_08EFB408
    .4byte gDataPtr_08EFB414
    .global gDataPtr_08EFB420
gDataPtr_08EFB420:
    .4byte gDataPtr_08EF5098
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EFB42C
gDataPtr_08EFB42C:
    .4byte gDataPtr_08EF70ED
    .4byte gDataPtr_08EFB438
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EFB438
gDataPtr_08EFB438:
    .4byte gDataPtr_08EF9487
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EFB444
gDataPtr_08EFB444:
    .4byte gDataPtr_08EFA3B5
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EFB450
gDataPtr_08EFB450:
    .4byte gDataPtr_08EFB112
    .4byte gNullScript
    .4byte gNullScript
    .incbin "baserom.gba", 0xEFB45C, 0x30
    .global gDataPtr_08EFB48C
gDataPtr_08EFB48C:
    .incbin "baserom.gba", 0xEFB48C, 0xC
    .global gDataPtr_08EFB498
gDataPtr_08EFB498:
    .incbin "baserom.gba", 0xEFB498, 0xB35
    .global gDataPtr_08EFBFCD
gDataPtr_08EFBFCD:
    .incbin "baserom.gba", 0xEFBFCD, 0x119
    .global gDataPtr_08EFC0E6
gDataPtr_08EFC0E6:
    .incbin "baserom.gba", 0xEFC0E6, 0x209
    .global gDataPtr_08EFC2EF
gDataPtr_08EFC2EF:
    .incbin "baserom.gba", 0xEFC2EF, 0x3AC
    .global gDataPtr_08EFC69B
gDataPtr_08EFC69B:
    .incbin "baserom.gba", 0xEFC69B, 0x172
    .global gDataPtr_08EFC80D
gDataPtr_08EFC80D:
    .incbin "baserom.gba", 0xEFC80D, 0x38F
    .global gDataPtr_08EFCB9C
gDataPtr_08EFCB9C:
    .incbin "baserom.gba", 0xEFCB9C, 0x662
    .global gDataPtr_08EFD1FE
gDataPtr_08EFD1FE:
    .incbin "baserom.gba", 0xEFD1FE, 0x23C
    .global gDataPtr_08EFD43A
gDataPtr_08EFD43A:
    .incbin "baserom.gba", 0xEFD43A, 0x180
    .global gDataPtr_08EFD5BA
gDataPtr_08EFD5BA:
    .incbin "baserom.gba", 0xEFD5BA, 0x11E
    .global gDataPtr_08EFD6D8
gDataPtr_08EFD6D8:
    .incbin "baserom.gba", 0xEFD6D8, 0x34D
    .global gDataPtr_08EFDA25
gDataPtr_08EFDA25:
    .incbin "baserom.gba", 0xEFDA25, 0x14
    .global gDataPtr_08EFDA39
gDataPtr_08EFDA39:
    .incbin "baserom.gba", 0xEFDA39, 0x11
    .global gDataPtr_08EFDA4A
gDataPtr_08EFDA4A:
    .incbin "baserom.gba", 0xEFDA4A, 0xE
    .global gDataPtr_08EFDA58
gDataPtr_08EFDA58:
    .4byte gDataPtr_08EFB498
    .4byte gDataPtr_08EFDA64
    .4byte gNullScript
    .global gDataPtr_08EFDA64
gDataPtr_08EFDA64:
    .4byte gDataPtr_08EFBFCD
    .4byte gDataPtr_08EFDA70
    .4byte gDataPtr_08EFDA7C
    .global gDataPtr_08EFDA70
gDataPtr_08EFDA70:
    .4byte gDataPtr_08EFC0E6
    .4byte gDataPtr_08EFDA94
    .4byte gNullScript
    .global gDataPtr_08EFDA7C
gDataPtr_08EFDA7C:
    .4byte gDataPtr_08EFC2EF
    .4byte gDataPtr_08EFDA88
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EFDA88
gDataPtr_08EFDA88:
    .4byte gDataPtr_08EFC69B
    .4byte gDataPtr_08EFDA94
    .4byte gNullScript
    .global gDataPtr_08EFDA94
gDataPtr_08EFDA94:
    .4byte gDataPtr_08EFC80D
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EFDAA0
gDataPtr_08EFDAA0:
    .4byte gDataPtr_08EFCB9C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EFDAAC
gDataPtr_08EFDAAC:
    .4byte gDataPtr_08EFD1FE
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EFDAB8
gDataPtr_08EFDAB8:
    .4byte gDataPtr_08EFD43A
    .4byte gDataPtr_08EFDAC4
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08EFDAC4
gDataPtr_08EFDAC4:
    .4byte gDataPtr_08EFD5BA
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EFDAD0
gDataPtr_08EFDAD0:
    .4byte gDataPtr_08EFD6D8
    .4byte gDataPtr_08EFDADC
    .4byte gDataPtr_08EFDAF4
    .global gDataPtr_08EFDADC
gDataPtr_08EFDADC:
    .4byte gDataPtr_08EFDA25
    .4byte gDataPtr_08EFDAE8
    .4byte gDataPtr_08EFDAF4
    .global gDataPtr_08EFDAE8
gDataPtr_08EFDAE8:
    .4byte gDataPtr_08EFDA39
    .4byte gDataPtr_08EFDAF4
    .4byte gNullScript
    .global gDataPtr_08EFDAF4
gDataPtr_08EFDAF4:
    .4byte gDataPtr_08EFDA4A
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08EFDB00
gDataPtr_08EFDB00:
    .incbin "baserom.gba", 0xEFDB00, 0x1052
    .global gDataPtr_08EFEB52
gDataPtr_08EFEB52:
    .incbin "baserom.gba", 0xEFEB52, 0x5FE
    .global gDataPtr_08EFF150
gDataPtr_08EFF150:
    .incbin "baserom.gba", 0xEFF150, 0x730
    .global gDataPtr_08EFF880
gDataPtr_08EFF880:
    .incbin "baserom.gba", 0xEFF880, 0x1B3
    .global gDataPtr_08EFFA33
gDataPtr_08EFFA33:
    .incbin "baserom.gba", 0xEFFA33, 0x158D
    .global gDataPtr_08F00FC0
gDataPtr_08F00FC0:
    .incbin "baserom.gba", 0xF00FC0, 0x23C
    .global gDataPtr_08F011FC
gDataPtr_08F011FC:
    .incbin "baserom.gba", 0xF011FC, 0x180
    .global gDataPtr_08F0137C
gDataPtr_08F0137C:
    .incbin "baserom.gba", 0xF0137C, 0x11E
    .global gDataPtr_08F0149A
gDataPtr_08F0149A:
    .incbin "baserom.gba", 0xF0149A, 0x4
    .global gDataPtr_08F0149E
gDataPtr_08F0149E:
    .incbin "baserom.gba", 0xF0149E, 0x20A
    .global gDataPtr_08F016A8
gDataPtr_08F016A8:
    .incbin "baserom.gba", 0xF016A8, 0x253
    .global gDataPtr_08F018FB
gDataPtr_08F018FB:
    .incbin "baserom.gba", 0xF018FB, 0x1CF
    .global gDataPtr_08F01ACA
gDataPtr_08F01ACA:
    .incbin "baserom.gba", 0xF01ACA, 0x4
    .global gDataPtr_08F01ACE
gDataPtr_08F01ACE:
    .incbin "baserom.gba", 0xF01ACE, 0x217
    .global gDataPtr_08F01CE5
gDataPtr_08F01CE5:
    .incbin "baserom.gba", 0xF01CE5, 0x20E
    .global gDataPtr_08F01EF3
gDataPtr_08F01EF3:
    .incbin "baserom.gba", 0xF01EF3, 0x297
    .global gDataPtr_08F0218A
gDataPtr_08F0218A:
    .incbin "baserom.gba", 0xF0218A, 0xC8A
    .global gDataPtr_08F02E14
gDataPtr_08F02E14:
    .incbin "baserom.gba", 0xF02E14, 0x1B3
    .global gDataPtr_08F02FC7
gDataPtr_08F02FC7:
    .incbin "baserom.gba", 0xF02FC7, 0x21D
    .global gDataPtr_08F031E4
gDataPtr_08F031E4:
    .incbin "baserom.gba", 0xF031E4, 0x303
    .global gDataPtr_08F034E7
gDataPtr_08F034E7:
    .incbin "baserom.gba", 0xF034E7, 0x2D9
    .global gDataPtr_08F037C0
gDataPtr_08F037C0:
    .incbin "baserom.gba", 0xF037C0, 0x201
    .global gDataPtr_08F039C1
gDataPtr_08F039C1:
    .incbin "baserom.gba", 0xF039C1, 0xB
    .global gDataPtr_08F039CC
gDataPtr_08F039CC:
    .4byte gDataPtr_08EFDB00
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F039D8
gDataPtr_08F039D8:
    .4byte gDataPtr_08EFEB52
    .4byte gDataPtr_08F039E4
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08F039E4
gDataPtr_08F039E4:
    .4byte gDataPtr_08EFF150
    .4byte gDataPtr_08F039FC
    .4byte gDataPtr_08F039F0
    .global gDataPtr_08F039F0
gDataPtr_08F039F0:
    .4byte gDataPtr_08EFF880
    .4byte gDataPtr_08F039FC
    .4byte gDataPtr_08F039F0
    .global gDataPtr_08F039FC
gDataPtr_08F039FC:
    .4byte gDataPtr_08EFFA33
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F03A08
gDataPtr_08F03A08:
    .4byte gDataPtr_08F00FC0
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F03A14
gDataPtr_08F03A14:
    .4byte gDataPtr_08F011FC
    .4byte gDataPtr_08F03A20
    .4byte gDataPtr_08F03A2C
    .global gDataPtr_08F03A20
gDataPtr_08F03A20:
    .4byte gDataPtr_08F0137C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F03A2C
gDataPtr_08F03A2C:
    .4byte gDataPtr_08F0149A
    .4byte gDataPtr_08F0404C
    .4byte gNullScript
    .global gDataPtr_08F03A38
gDataPtr_08F03A38:
    .4byte gDataPtr_08F0149E
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F03A44
gDataPtr_08F03A44:
    .4byte gDataPtr_08F016A8
    .4byte gDataPtr_08F03A50
    .4byte gDataPtr_08F03A5C
    .global gDataPtr_08F03A50
gDataPtr_08F03A50:
    .4byte gDataPtr_08F018FB
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F03A5C
gDataPtr_08F03A5C:
    .4byte gDataPtr_08F01ACA
    .4byte gDataPtr_08F0404C
    .4byte gNullScript
    .global gDataPtr_08F03A68
gDataPtr_08F03A68:
    .4byte gDataPtr_08F01ACE
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F03A74
gDataPtr_08F03A74:
    .4byte gDataPtr_08F01CE5
    .4byte gDataPtr_08F03A80
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08F03A80
gDataPtr_08F03A80:
    .4byte gDataPtr_08F01EF3
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F03A8C
gDataPtr_08F03A8C:
    .4byte gDataPtr_08F0218A
    .4byte gDataPtr_08F03AA4
    .4byte gDataPtr_08F03A98
    .global gDataPtr_08F03A98
gDataPtr_08F03A98:
    .4byte gDataPtr_08F02E14
    .4byte gDataPtr_08F03AA4
    .4byte gDataPtr_08F03A98
    .global gDataPtr_08F03AA4
gDataPtr_08F03AA4:
    .4byte gDataPtr_08F02FC7
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F03AB0
gDataPtr_08F03AB0:
    .4byte gDataPtr_08F031E4
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F03ABC
gDataPtr_08F03ABC:
    .4byte gDataPtr_08F034E7
    .4byte gDataPtr_08F03AC8
    .4byte gDataPtr_08F0404C
    .global gDataPtr_08F03AC8
gDataPtr_08F03AC8:
    .4byte gDataPtr_08F037C0
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F03AD4
gDataPtr_08F03AD4:
    .4byte gDataPtr_08F039C1
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F03AE0
gDataPtr_08F03AE0:
    .incbin "baserom.gba", 0xF03AE0, 0x1
    .global gDataPtr_08F03AE1
gDataPtr_08F03AE1:
    .incbin "baserom.gba", 0xF03AE1, 0x2
    .global gDataPtr_08F03AE3
gDataPtr_08F03AE3:
    .incbin "baserom.gba", 0xF03AE3, 0x9
    .global gDataPtr_08F03AEC
gDataPtr_08F03AEC:
    .incbin "baserom.gba", 0xF03AEC, 0xB
    .global gDataPtr_08F03AF7
gDataPtr_08F03AF7:
    .incbin "baserom.gba", 0xF03AF7, 0x4
    .global gDataPtr_08F03AFB
gDataPtr_08F03AFB:
    .incbin "baserom.gba", 0xF03AFB, 0x4
    .global gDataPtr_08F03AFF
gDataPtr_08F03AFF:
    .incbin "baserom.gba", 0xF03AFF, 0x7
    .global gDataPtr_08F03B06
gDataPtr_08F03B06:
    .incbin "baserom.gba", 0xF03B06, 0x4F
    .global gDataPtr_08F03B55
gDataPtr_08F03B55:
    .incbin "baserom.gba", 0xF03B55, 0x24
    .global gDataPtr_08F03B79
gDataPtr_08F03B79:
    .incbin "baserom.gba", 0xF03B79, 0x5A
    .global gDataPtr_08F03BD3
gDataPtr_08F03BD3:
    .incbin "baserom.gba", 0xF03BD3, 0xE
    .global gDataPtr_08F03BE1
gDataPtr_08F03BE1:
    .incbin "baserom.gba", 0xF03BE1, 0x55
    .global gDataPtr_08F03C36
gDataPtr_08F03C36:
    .incbin "baserom.gba", 0xF03C36, 0x10
    .global gDataPtr_08F03C46
gDataPtr_08F03C46:
    .incbin "baserom.gba", 0xF03C46, 0x56
    .global gDataPtr_08F03C9C
gDataPtr_08F03C9C:
    .incbin "baserom.gba", 0xF03C9C, 0x10
    .global gDataPtr_08F03CAC
gDataPtr_08F03CAC:
    .incbin "baserom.gba", 0xF03CAC, 0x4C
    .global gDataPtr_08F03CF8
gDataPtr_08F03CF8:
    .incbin "baserom.gba", 0xF03CF8, 0x10
    .global gDataPtr_08F03D08
gDataPtr_08F03D08:
    .incbin "baserom.gba", 0xF03D08, 0x4C
    .global gDataPtr_08F03D54
gDataPtr_08F03D54:
    .incbin "baserom.gba", 0xF03D54, 0x10
    .global gDataPtr_08F03D64
gDataPtr_08F03D64:
    .incbin "baserom.gba", 0xF03D64, 0x4D
    .global gDataPtr_08F03DB1
gDataPtr_08F03DB1:
    .incbin "baserom.gba", 0xF03DB1, 0x10
    .global gDataPtr_08F03DC1
gDataPtr_08F03DC1:
    .incbin "baserom.gba", 0xF03DC1, 0x50
    .global gDataPtr_08F03E11
gDataPtr_08F03E11:
    .incbin "baserom.gba", 0xF03E11, 0x10
    .global gDataPtr_08F03E21
gDataPtr_08F03E21:
    .incbin "baserom.gba", 0xF03E21, 0x5A
    .global gDataPtr_08F03E7B
gDataPtr_08F03E7B:
    .incbin "baserom.gba", 0xF03E7B, 0x10
    .global gDataPtr_08F03E8B
gDataPtr_08F03E8B:
    .incbin "baserom.gba", 0xF03E8B, 0x5A
    .global gDataPtr_08F03EE5
gDataPtr_08F03EE5:
    .incbin "baserom.gba", 0xF03EE5, 0x10
    .global gDataPtr_08F03EF5
gDataPtr_08F03EF5:
    .incbin "baserom.gba", 0xF03EF5, 0x5A
    .global gDataPtr_08F03F4F
gDataPtr_08F03F4F:
    .incbin "baserom.gba", 0xF03F4F, 0x10
    .global gDataPtr_08F03F5F
gDataPtr_08F03F5F:
    .incbin "baserom.gba", 0xF03F5F, 0x57
    .global gDataPtr_08F03FB6
gDataPtr_08F03FB6:
    .incbin "baserom.gba", 0xF03FB6, 0x10
    .global gDataPtr_08F03FC6
gDataPtr_08F03FC6:
    .incbin "baserom.gba", 0xF03FC6, 0x5
    .global gDataPtr_08F03FCB
gDataPtr_08F03FCB:
    .incbin "baserom.gba", 0xF03FCB, 0x5
    .global gDataPtr_08F03FD0
gDataPtr_08F03FD0:
    .incbin "baserom.gba", 0xF03FD0, 0x5
    .global gDataPtr_08F03FD5
gDataPtr_08F03FD5:
    .incbin "baserom.gba", 0xF03FD5, 0x5
    .global gDataPtr_08F03FDA
gDataPtr_08F03FDA:
    .incbin "baserom.gba", 0xF03FDA, 0x4
    .global gDataPtr_08F03FDE
gDataPtr_08F03FDE:
    .incbin "baserom.gba", 0xF03FDE, 0x4
    .global gDataPtr_08F03FE2
gDataPtr_08F03FE2:
    .incbin "baserom.gba", 0xF03FE2, 0x4
    .global gDataPtr_08F03FE6
gDataPtr_08F03FE6:
    .incbin "baserom.gba", 0xF03FE6, 0x4
    .global gDataPtr_08F03FEA
gDataPtr_08F03FEA:
    .incbin "baserom.gba", 0xF03FEA, 0xD
    .global gDataPtr_08F03FF7
gDataPtr_08F03FF7:
    .incbin "baserom.gba", 0xF03FF7, 0xD
    .global gDataPtr_08F04004
gDataPtr_08F04004:
    .incbin "baserom.gba", 0xF04004, 0xD
    .global gDataPtr_08F04011
gDataPtr_08F04011:
    .incbin "baserom.gba", 0xF04011, 0xD
    .global gDataPtr_08F0401E
gDataPtr_08F0401E:
    .incbin "baserom.gba", 0xF0401E, 0x4
    .global gDataPtr_08F04022
gDataPtr_08F04022:
    .incbin "baserom.gba", 0xF04022, 0x7
    .global gDataPtr_08F04029
gDataPtr_08F04029:
    .incbin "baserom.gba", 0xF04029, 0xB
    .global gDataPtr_08F04034
gDataPtr_08F04034:
    .4byte gDataPtr_08F03AE0
    .4byte gNullScript
    .4byte gNullScript
    .global gNullScript
gNullScript:
    .4byte gDataPtr_08F03AE1
    .incbin "baserom.gba", 0xF04044, 0x8
    .global gDataPtr_08F0404C
gDataPtr_08F0404C:
    .4byte gDataPtr_08F03AE3
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F04058
gDataPtr_08F04058:
    .4byte gDataPtr_08F03AEC
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F04064
gDataPtr_08F04064:
    .4byte gDataPtr_08F03AF7
    .4byte gDataPtr_08F04244
    .4byte gNullScript
    .global gDataPtr_08F04070
gDataPtr_08F04070:
    .4byte gDataPtr_08F03AFB
    .4byte gDataPtr_08F0407C
    .4byte gNullScript
    .global gDataPtr_08F0407C
gDataPtr_08F0407C:
    .4byte gDataPtr_08F03AFF
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F04088
gDataPtr_08F04088:
    .4byte gDataPtr_08F03B06
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F04094
gDataPtr_08F04094:
    .4byte gDataPtr_08F03B55
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F040A0
gDataPtr_08F040A0:
    .4byte gDataPtr_08F03B79
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F040AC
gDataPtr_08F040AC:
    .4byte gDataPtr_08F03BD3
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F040B8
gDataPtr_08F040B8:
    .4byte gDataPtr_08F03BE1
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F040C4
gDataPtr_08F040C4:
    .4byte gDataPtr_08F03C36
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F040D0
gDataPtr_08F040D0:
    .4byte gDataPtr_08F03C46
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F040DC
gDataPtr_08F040DC:
    .4byte gDataPtr_08F03C9C
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F040E8
gDataPtr_08F040E8:
    .4byte gDataPtr_08F03CAC
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F040F4
gDataPtr_08F040F4:
    .4byte gDataPtr_08F03CF8
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F04100
gDataPtr_08F04100:
    .4byte gDataPtr_08F03D08
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F0410C
gDataPtr_08F0410C:
    .4byte gDataPtr_08F03D54
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F04118
gDataPtr_08F04118:
    .4byte gDataPtr_08F03D64
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F04124
gDataPtr_08F04124:
    .4byte gDataPtr_08F03DB1
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F04130
gDataPtr_08F04130:
    .4byte gDataPtr_08F03DC1
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F0413C
gDataPtr_08F0413C:
    .4byte gDataPtr_08F03E11
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F04148
gDataPtr_08F04148:
    .4byte gDataPtr_08F03E21
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F04154
gDataPtr_08F04154:
    .4byte gDataPtr_08F03E7B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F04160
gDataPtr_08F04160:
    .4byte gDataPtr_08F03E8B
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F0416C
gDataPtr_08F0416C:
    .4byte gDataPtr_08F03EE5
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F04178
gDataPtr_08F04178:
    .4byte gDataPtr_08F03EF5
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F04184
gDataPtr_08F04184:
    .4byte gDataPtr_08F03F4F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F04190
gDataPtr_08F04190:
    .4byte gDataPtr_08F03F5F
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F0419C
gDataPtr_08F0419C:
    .4byte gDataPtr_08F03FB6
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F041A8
gDataPtr_08F041A8:
    .4byte gDataPtr_08F03FC6
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F041B4
gDataPtr_08F041B4:
    .4byte gDataPtr_08F03FCB
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F041C0
gDataPtr_08F041C0:
    .4byte gDataPtr_08F03FD0
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F041CC
gDataPtr_08F041CC:
    .4byte gDataPtr_08F03FD5
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F041D8
gDataPtr_08F041D8:
    .4byte gDataPtr_08F03FDA
    .4byte gDataPtr_08F04208
    .4byte gDataPtr_08F041E4
    .global gDataPtr_08F041E4
gDataPtr_08F041E4:
    .4byte gDataPtr_08F03FDE
    .4byte gDataPtr_08F04214
    .4byte gDataPtr_08F041F0
    .global gDataPtr_08F041F0
gDataPtr_08F041F0:
    .4byte gDataPtr_08F03FE2
    .4byte gDataPtr_08F04220
    .4byte gDataPtr_08F041FC
    .global gDataPtr_08F041FC
gDataPtr_08F041FC:
    .4byte gDataPtr_08F03FE6
    .4byte gDataPtr_08F0422C
    .4byte gNullScript
    .global gDataPtr_08F04208
gDataPtr_08F04208:
    .4byte gDataPtr_08F03FEA
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F04214
gDataPtr_08F04214:
    .4byte gDataPtr_08F03FF7
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F04220
gDataPtr_08F04220:
    .4byte gDataPtr_08F04004
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F0422C
gDataPtr_08F0422C:
    .4byte gDataPtr_08F04011
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F04238
gDataPtr_08F04238:
    .4byte gDataPtr_08F0401E
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F04244
gDataPtr_08F04244:
    .4byte gDataPtr_08F04022
    .4byte gNullScript
    .4byte gNullScript
    .global gDataPtr_08F04250
gDataPtr_08F04250:
    .4byte gDataPtr_08F04029
    .4byte gNullScript
    .4byte gNullScript
    .4byte gDataPtr_08E349DC
    .4byte gDataPtr_08E349E8
    .4byte gDataPtr_08E349F4
    .4byte gDataPtr_08E34A00
    .4byte gDataPtr_08E34A0C
    .4byte gDataPtr_08E34A18
    .4byte gDataPtr_08E34A24
    .4byte gDataPtr_08E34A30
    .4byte gDataPtr_08E34A3C
    .4byte gDataPtr_08E34A48
    .4byte gDataPtr_08E34A54
    .4byte gDataPtr_08E34A60
    .4byte gDataPtr_08E34A6C
    .4byte gDataPtr_08E34A78
    .4byte gDataPtr_08E34A84
    .4byte gDataPtr_08E34A90
    .4byte gDataPtr_08E34A9C
    .4byte gDataPtr_08E34AA8
    .4byte gDataPtr_08E34AB4
    .4byte gDataPtr_08E34AC0
    .4byte gDataPtr_08E34ACC
    .4byte gDataPtr_08E34AD8
    .4byte gDataPtr_08E34AE4
    .4byte gDataPtr_08E34AF0
    .4byte gDataPtr_08E34AFC
    .4byte gDataPtr_08E34B08
    .4byte gDataPtr_08E34B14
    .4byte gDataPtr_08E34B20
    .4byte gDataPtr_08E34B2C
    .4byte gDataPtr_08E34B38
    .4byte gDataPtr_08E34B44
    .4byte gDataPtr_08E34B50
    .4byte gDataPtr_08E34B5C
    .4byte gDataPtr_08E34B68
    .4byte gDataPtr_08E34B74
    .4byte gDataPtr_08E34B80
    .4byte gDataPtr_08E34B8C
    .4byte gDataPtr_08E34B98
    .4byte gDataPtr_08E34BA4
    .4byte gDataPtr_08E34BB0
    .4byte gDataPtr_08E34BBC
    .4byte gDataPtr_08E34BC8
    .4byte gDataPtr_08E34BD4
    .4byte gDataPtr_08E34BE0
    .4byte gDataPtr_08E34BEC
    .4byte gDataPtr_08E34BF8
    .4byte gDataPtr_08E34C04
    .4byte gDataPtr_08E34C10
    .4byte gDataPtr_08E34C1C
    .4byte gDataPtr_08E34C28
    .4byte gDataPtr_08E34C34
    .4byte gDataPtr_08E34C40
    .4byte gDataPtr_08E34C4C
    .4byte gDataPtr_08E34C58
    .4byte gDataPtr_08E34C64
    .4byte gDataPtr_08E34C70
    .4byte gDataPtr_08E34C7C
    .4byte gDataPtr_08E34C88
    .4byte gDataPtr_08E34C94
    .4byte gDataPtr_08E34CA0
    .4byte gDataPtr_08E34CAC
    .4byte gDataPtr_08E34CB8
    .4byte gDataPtr_08E34CC4
    .4byte gDataPtr_08E34CD0
    .4byte gDataPtr_08E34CDC
    .4byte gDataPtr_08E34CE8
    .4byte gDataPtr_08E34CF4
    .4byte gDataPtr_08E34D00
    .4byte gDataPtr_08E34D0C
    .4byte gDataPtr_08E34D18
    .4byte gDataPtr_08E34D24
    .4byte gDataPtr_08E34D30
    .4byte gDataPtr_08E34D3C
    .4byte gDataPtr_08E34D48
    .4byte gDataPtr_08E34D54
    .4byte gDataPtr_08E34D60
    .4byte gDataPtr_08E34D6C
    .4byte gDataPtr_08E34D78
    .4byte gDataPtr_08E34D84
    .4byte gDataPtr_08E34D90
    .4byte gDataPtr_08E34D9C
    .4byte gDataPtr_08E34DA8
    .4byte gDataPtr_08E34DB4
    .4byte gDataPtr_08E34DC0
    .4byte gDataPtr_08E34DCC
    .4byte gDataPtr_08E34DD8
    .4byte gDataPtr_08E34DE4
    .4byte gDataPtr_08E34DF0
    .4byte gDataPtr_08E34DFC
    .4byte gDataPtr_08E34E08
    .4byte gDataPtr_08E34E14
    .4byte gDataPtr_08E34E20
    .4byte gDataPtr_08E34E2C
    .4byte gDataPtr_08E34E38
    .4byte gDataPtr_08E34E44
    .4byte gDataPtr_08E34E50
    .4byte gDataPtr_08E34E5C
    .4byte gDataPtr_08E34E68
    .4byte gDataPtr_08E34E74
    .4byte gDataPtr_08E34E80
    .4byte gDataPtr_08E34E8C
    .4byte gDataPtr_08E34E98
    .4byte gDataPtr_08E34EA4
    .4byte gDataPtr_08E34EB0
    .4byte gDataPtr_08E34EBC
    .4byte gDataPtr_08E34EC8
    .4byte gDataPtr_08E34ED4
    .4byte gDataPtr_08E34EE0
    .4byte gDataPtr_08E34EEC
    .4byte gDataPtr_08E34EF8
    .4byte gDataPtr_08E34F04
    .4byte gDataPtr_08E34F10
    .4byte gDataPtr_08E34F1C
    .4byte gDataPtr_08E34F28
    .4byte gDataPtr_08E42670
    .4byte gDataPtr_08E4267C
    .4byte gDataPtr_08E42688
    .4byte gDataPtr_08E42694
    .4byte gDataPtr_08E426A0
    .4byte gDataPtr_08E426AC
    .4byte gDataPtr_08E426B8
    .4byte gDataPtr_08E426C4
    .4byte gDataPtr_08E426D0
    .4byte gDataPtr_08E426DC
    .4byte gDataPtr_08E426E8
    .4byte gDataPtr_08E426F4
    .4byte gDataPtr_08E42700
    .4byte gDataPtr_08E4270C
    .4byte gDataPtr_08E42718
    .4byte gDataPtr_08E42724
    .4byte gDataPtr_08E42730
    .4byte gDataPtr_08E4273C
    .4byte gDataPtr_08E42748
    .4byte gDataPtr_08E42754
    .4byte gDataPtr_08E42760
    .4byte gDataPtr_08E4276C
    .4byte gDataPtr_08E42778
    .4byte gDataPtr_08E42784
    .4byte gDataPtr_08E42790
    .4byte gDataPtr_08E4279C
    .4byte gDataPtr_08E427A8
    .4byte gDataPtr_08E427B4
    .4byte gDataPtr_08E427C0
    .4byte gDataPtr_08E427CC
    .4byte gDataPtr_08E427D8
    .4byte gDataPtr_08E427E4
    .4byte gDataPtr_08E427F0
    .4byte gDataPtr_08E427FC
    .4byte gDataPtr_08E42808
    .4byte gDataPtr_08E42814
    .4byte gDataPtr_08E42820
    .4byte gDataPtr_08E4282C
    .4byte gDataPtr_08E42838
    .4byte gDataPtr_08E42844
    .4byte gDataPtr_08E42850
    .4byte gDataPtr_08E4285C
    .4byte gDataPtr_08E42868
    .4byte gDataPtr_08E42874
    .4byte gDataPtr_08E42880
    .4byte gDataPtr_08E4288C
    .4byte gDataPtr_08E42898
    .4byte gDataPtr_08E428A4
    .4byte gDataPtr_08E428B0
    .4byte gDataPtr_08E428BC
    .4byte gDataPtr_08E428C8
    .4byte gDataPtr_08E428D4
    .4byte gDataPtr_08E428E0
    .4byte gDataPtr_08E428EC
    .4byte gDataPtr_08E428F8
    .4byte gDataPtr_08E42904
    .4byte gDataPtr_08E42910
    .4byte gDataPtr_08E4291C
    .4byte gDataPtr_08E42928
    .4byte gDataPtr_08E42934
    .4byte gDataPtr_08E42940
    .4byte gDataPtr_08E477DC
    .4byte gDataPtr_08E477E8
    .4byte gDataPtr_08E477F4
    .4byte gDataPtr_08E47800
    .4byte gDataPtr_08E4780C
    .4byte gDataPtr_08E47818
    .4byte gDataPtr_08E47824
    .4byte gDataPtr_08E47830
    .4byte gDataPtr_08E4783C
    .4byte gDataPtr_08E47848
    .4byte gDataPtr_08E47854
    .4byte gDataPtr_08E47860
    .4byte gDataPtr_08E4786C
    .4byte gDataPtr_08E47878
    .4byte gDataPtr_08E47884
    .4byte gDataPtr_08E47890
    .4byte gDataPtr_08E4789C
    .4byte gDataPtr_08E478A8
    .4byte gDataPtr_08E478B4
    .4byte gDataPtr_08E478C0
    .4byte gDataPtr_08E478CC
    .4byte gDataPtr_08E478D8
    .4byte gDataPtr_08E478E4
    .4byte gDataPtr_08E478F0
    .4byte gDataPtr_08E478FC
    .4byte gDataPtr_08E47908
    .4byte gDataPtr_08E47914
    .4byte gDataPtr_08E47920
    .4byte gDataPtr_08E4792C
    .4byte gDataPtr_08E47938
    .4byte gDataPtr_08E47944
    .4byte gDataPtr_08E47950
    .4byte gDataPtr_08E4795C
    .4byte gDataPtr_08E47968
    .4byte gDataPtr_08E47974
    .4byte gDataPtr_08E47980
    .4byte gDataPtr_08E4798C
    .4byte gDataPtr_08E47998
    .4byte gDataPtr_08E479A4
    .4byte gDataPtr_08E479B0
    .4byte gDataPtr_08E479BC
    .4byte gDataPtr_08E479C8
    .4byte gDataPtr_08E4A8A4
    .4byte gDataPtr_08E4A8B0
    .4byte gDataPtr_08E4A8BC
    .4byte gDataPtr_08E4A8C8
    .4byte gDataPtr_08E4A8D4
    .4byte gDataPtr_08E4A8E0
    .4byte gDataPtr_08E4A8EC
    .4byte gDataPtr_08E4A8F8
    .4byte gDataPtr_08E4A904
    .4byte gDataPtr_08E4A910
    .4byte gDataPtr_08E4A91C
    .4byte gDataPtr_08E4A928
    .4byte gDataPtr_08E4A934
    .4byte gDataPtr_08E4A940
    .4byte gDataPtr_08E4A94C
    .4byte gDataPtr_08E4A958
    .4byte gDataPtr_08E4A964
    .4byte gDataPtr_08E4A970
    .4byte gDataPtr_08E4A97C
    .4byte gDataPtr_08E4A988
    .4byte gDataPtr_08E4A994
    .4byte gDataPtr_08E4A9A0
    .4byte gDataPtr_08E4A9AC
    .4byte gDataPtr_08E4A9B8
    .4byte gDataPtr_08E4A9C4
    .4byte gDataPtr_08E4A9D0
    .4byte gDataPtr_08E4A9DC
    .4byte gDataPtr_08E4A9E8
    .4byte gDataPtr_08E4A9F4
    .4byte gDataPtr_08E4AA00
    .4byte gDataPtr_08E4AA0C
    .4byte gDataPtr_08E4AA18
    .4byte gDataPtr_08E4AA24
    .4byte gDataPtr_08E4AA30
    .4byte gDataPtr_08E4AA3C
    .4byte gDataPtr_08E4AA48
    .4byte gDataPtr_08E4AA54
    .4byte gDataPtr_08E4AA60
    .4byte gDataPtr_08E4AA6C
    .4byte gDataPtr_08E4AA78
    .4byte gDataPtr_08E4AA84
    .4byte gDataPtr_08E4AA90
    .4byte gDataPtr_08E4AA9C
    .4byte gDataPtr_08E4AAA8
    .4byte gDataPtr_08E4AAB4
    .4byte gDataPtr_08E4AAC0
    .4byte gDataPtr_08E4AACC
    .4byte gDataPtr_08E4AAD8
    .4byte gDataPtr_08E4AAE4
    .4byte gDataPtr_08E4D03C
    .4byte gDataPtr_08E4D048
    .4byte gDataPtr_08E4D054
    .4byte gDataPtr_08E4D060
    .4byte gDataPtr_08E4D06C
    .4byte gDataPtr_08E4D078
    .4byte gDataPtr_08E4D084
    .4byte gDataPtr_08E4D090
    .4byte gDataPtr_08E4D09C
    .4byte gDataPtr_08E4D0A8
    .4byte gDataPtr_08E4D0B4
    .4byte gDataPtr_08E4D0C0
    .4byte gDataPtr_08E4D0CC
    .4byte gDataPtr_08E4D0D8
    .4byte gDataPtr_08E4D0E4
    .4byte gDataPtr_08E4D0F0
    .4byte gDataPtr_08E4D0FC
    .4byte gDataPtr_08E4D108
    .4byte gDataPtr_08E4D114
    .4byte gDataPtr_08E4D120
    .4byte gDataPtr_08E4D12C
    .4byte gDataPtr_08E4D138
    .4byte gDataPtr_08E4D144
    .4byte gDataPtr_08E4D150
    .4byte gDataPtr_08E4D15C
    .4byte gDataPtr_08E4D168
    .4byte gDataPtr_08E4D174
    .4byte gDataPtr_08E4D180
    .4byte gDataPtr_08E4D18C
    .4byte gDataPtr_08E4D198
    .4byte gDataPtr_08E4D1A4
    .4byte gDataPtr_08E4D1B0
    .4byte gDataPtr_08E4D1BC
    .4byte gDataPtr_08E4D1C8
    .4byte gDataPtr_08E4D1D4
    .4byte gDataPtr_08E50EA8
    .4byte gDataPtr_08E50EB4
    .4byte gDataPtr_08E50EC0
    .4byte gDataPtr_08E50ECC
    .4byte gDataPtr_08E50ED8
    .4byte gDataPtr_08E50EE4
    .4byte gDataPtr_08E50EF0
    .4byte gDataPtr_08E50EFC
    .4byte gDataPtr_08E50F08
    .4byte gDataPtr_08E50F14
    .4byte gDataPtr_08E50F20
    .4byte gDataPtr_08E50F2C
    .4byte gDataPtr_08E50F38
    .4byte gDataPtr_08E50F44
    .4byte gDataPtr_08E50F50
    .4byte gDataPtr_08E50F5C
    .4byte gDataPtr_08E50F68
    .4byte gDataPtr_08E50F74
    .4byte gDataPtr_08E50F80
    .4byte gDataPtr_08E50F8C
    .4byte gDataPtr_08E50F98
    .4byte gDataPtr_08E50FA4
    .4byte gDataPtr_08E50FB0
    .4byte gDataPtr_08E50FBC
    .4byte gDataPtr_08E50FC8
    .4byte gDataPtr_08E50FD4
    .4byte gDataPtr_08E50FE0
    .4byte gDataPtr_08E50FEC
    .4byte gDataPtr_08E50FF8
    .4byte gDataPtr_08E51004
    .4byte gDataPtr_08E51010
    .4byte gDataPtr_08E5101C
    .4byte gDataPtr_08E51028
    .4byte gDataPtr_08E51034
    .4byte gDataPtr_08E51040
    .4byte gDataPtr_08E5104C
    .4byte gDataPtr_08E51058
    .4byte gDataPtr_08E51064
    .4byte gDataPtr_08E51070
    .4byte gDataPtr_08E5107C
    .4byte gDataPtr_08E51088
    .4byte gDataPtr_08E51094
    .4byte gDataPtr_08E5CBB8
    .4byte gDataPtr_08E5CBC4
    .4byte gDataPtr_08E5CBD0
    .4byte gDataPtr_08E5CBDC
    .4byte gDataPtr_08E5CBE8
    .4byte gDataPtr_08E5CBF4
    .4byte gDataPtr_08E5CC00
    .4byte gDataPtr_08E5CC0C
    .4byte gDataPtr_08E5CC18
    .4byte gDataPtr_08E5CC24
    .4byte gDataPtr_08E5CC30
    .4byte gDataPtr_08E5CC3C
    .4byte gDataPtr_08E5CC48
    .4byte gDataPtr_08E5CC54
    .4byte gDataPtr_08E5CC60
    .4byte gDataPtr_08E5CC6C
    .4byte gDataPtr_08E5CC78
    .4byte gDataPtr_08E5CC84
    .4byte gDataPtr_08E5CC90
    .4byte gDataPtr_08E5CC9C
    .4byte gDataPtr_08E5CCA8
    .4byte gDataPtr_08E5CCB4
    .4byte gDataPtr_08E5CCC0
    .4byte gDataPtr_08E5CCCC
    .4byte gDataPtr_08E5CCD8
    .4byte gDataPtr_08E5CCE4
    .4byte gDataPtr_08E5CCF0
    .4byte gDataPtr_08E5CCFC
    .4byte gDataPtr_08E5CD08
    .4byte gDataPtr_08E5CD14
    .4byte gDataPtr_08E5CD20
    .4byte gDataPtr_08E5CD2C
    .4byte gDataPtr_08E5CD38
    .4byte gDataPtr_08E5CD44
    .4byte gDataPtr_08E5CD50
    .4byte gDataPtr_08E5CD5C
    .4byte gDataPtr_08E5CD68
    .4byte gDataPtr_08E5CD74
    .4byte gDataPtr_08E5CD80
    .4byte gDataPtr_08E5CD8C
    .4byte gDataPtr_08E5CD98
    .4byte gDataPtr_08E5CDA4
    .4byte gDataPtr_08E5CDB0
    .4byte gDataPtr_08E5CDBC
    .4byte gDataPtr_08E5CDC8
    .4byte gDataPtr_08E5CDD4
    .4byte gDataPtr_08E5CDE0
    .4byte gDataPtr_08E5CDEC
    .4byte gDataPtr_08E5CDF8
    .4byte gDataPtr_08E5CE04
    .4byte gDataPtr_08E5CE10
    .4byte gDataPtr_08E5F828
    .4byte gDataPtr_08E5F834
    .4byte gDataPtr_08E5F840
    .4byte gDataPtr_08E5F84C
    .4byte gDataPtr_08E5F858
    .4byte gDataPtr_08E5F864
    .4byte gDataPtr_08E5F870
    .4byte gDataPtr_08E5F87C
    .4byte gDataPtr_08E5F888
    .4byte gDataPtr_08E5F894
    .4byte gDataPtr_08E5F8A0
    .4byte gDataPtr_08E5F8AC
    .4byte gDataPtr_08E5F8B8
    .4byte gDataPtr_08E5F8C4
    .4byte gDataPtr_08E5F8D0
    .4byte gDataPtr_08E5F8DC
    .4byte gDataPtr_08E5F8E8
    .4byte gDataPtr_08E5F8F4
    .4byte gDataPtr_08E5F900
    .4byte gDataPtr_08E5F90C
    .4byte gDataPtr_08E5F918
    .4byte gDataPtr_08E5F924
    .4byte gDataPtr_08E5F930
    .4byte gDataPtr_08E5F93C
    .4byte gDataPtr_08E5F948
    .4byte gDataPtr_08E5F954
    .4byte gDataPtr_08E5F960
    .4byte gDataPtr_08E5F96C
    .4byte gDataPtr_08E5F978
    .4byte gDataPtr_08E5F984
    .4byte gDataPtr_08E5F990
    .4byte gDataPtr_08E5F99C
    .4byte gDataPtr_08E5F9A8
    .4byte gDataPtr_08E5F9B4
    .4byte gDataPtr_08E5F9F0
    .4byte gDataPtr_08E62154
    .4byte gDataPtr_08E62160
    .4byte gDataPtr_08E6216C
    .4byte gDataPtr_08E62178
    .4byte gDataPtr_08E62184
    .4byte gDataPtr_08E62190
    .4byte gDataPtr_08E6219C
    .4byte gDataPtr_08E621A8
    .4byte gDataPtr_08E621B4
    .4byte gDataPtr_08E621C0
    .4byte gDataPtr_08E621CC
    .4byte gDataPtr_08E621D8
    .4byte gDataPtr_08E621E4
    .4byte gDataPtr_08E621F0
    .4byte gDataPtr_08E63218
    .4byte gDataPtr_08E63224
    .4byte gDataPtr_08E63230
    .4byte gDataPtr_08E6323C
    .4byte gDataPtr_08E63248
    .4byte gDataPtr_08E63254
    .4byte gDataPtr_08E63260
    .4byte gDataPtr_08E6326C
    .4byte gDataPtr_08E63278
    .4byte gDataPtr_08E63284
    .4byte gDataPtr_08E63290
    .4byte gDataPtr_08E6329C
    .4byte gDataPtr_08E632A8
    .4byte gDataPtr_08E642EC
    .4byte gDataPtr_08E642F8
    .4byte gDataPtr_08E64304
    .4byte gDataPtr_08E64310
    .4byte gDataPtr_08E6431C
    .4byte gDataPtr_08E64328
    .4byte gDataPtr_08E64334
    .4byte gDataPtr_08E64340
    .4byte gDataPtr_08E6434C
    .4byte gDataPtr_08E64358
    .4byte gDataPtr_08E64364
    .4byte gDataPtr_08E64370
    .4byte gDataPtr_08E6437C
    .4byte gDataPtr_08E64388
    .4byte gDataPtr_08E6EF64
    .4byte gDataPtr_08E6EF70
    .4byte gDataPtr_08E6EF7C
    .4byte gDataPtr_08E6EF88
    .4byte gDataPtr_08E6EF94
    .4byte gDataPtr_08E6EFA0
    .4byte gDataPtr_08E6EFAC
    .4byte gDataPtr_08E6EFB8
    .4byte gDataPtr_08E6EFC4
    .4byte gDataPtr_08E6EFD0
    .4byte gDataPtr_08E6EFDC
    .4byte gDataPtr_08E6EFE8
    .4byte gDataPtr_08E6EFF4
    .4byte gDataPtr_08E6F000
    .4byte gDataPtr_08E6F00C
    .4byte gDataPtr_08E6F018
    .4byte gDataPtr_08E6F024
    .4byte gDataPtr_08E6F030
    .4byte gDataPtr_08E6F03C
    .4byte gDataPtr_08E6F048
    .4byte gDataPtr_08E6F054
    .4byte gDataPtr_08E6F060
    .4byte gDataPtr_08E6F06C
    .4byte gDataPtr_08E6F078
    .4byte gDataPtr_08E6F084
    .4byte gDataPtr_08E6F090
    .4byte gDataPtr_08E6F09C
    .4byte gDataPtr_08E6F0A8
    .4byte gDataPtr_08E6F0B4
    .4byte gDataPtr_08E6F0C0
    .4byte gDataPtr_08E6F0CC
    .4byte gDataPtr_08E6F0D8
    .4byte gDataPtr_08E6F0E4
    .4byte gDataPtr_08E6F0F0
    .4byte gDataPtr_08E6F0FC
    .4byte gDataPtr_08E6F108
    .4byte gDataPtr_08E6F114
    .4byte gDataPtr_08E6F120
    .4byte gDataPtr_08E6F12C
    .4byte gDataPtr_08E6F138
    .4byte gDataPtr_08E6F144
    .4byte gDataPtr_08E6F150
    .4byte gDataPtr_08E6F15C
    .4byte gDataPtr_08E6F168
    .4byte gDataPtr_08E6F174
    .4byte gDataPtr_08E6F180
    .4byte gDataPtr_08E6F18C
    .4byte gDataPtr_08E6F198
    .4byte gDataPtr_08E6F1A4
    .4byte gDataPtr_08E6F1B0
    .4byte gDataPtr_08E6F1BC
    .4byte gDataPtr_08E6F1C8
    .4byte gDataPtr_08E716A0
    .4byte gDataPtr_08E716AC
    .4byte gDataPtr_08E716B8
    .4byte gDataPtr_08E716C4
    .4byte gDataPtr_08E716D0
    .4byte gDataPtr_08E716DC
    .4byte gDataPtr_08E716E8
    .4byte gDataPtr_08E716F4
    .4byte gDataPtr_08E71700
    .4byte gDataPtr_08E7170C
    .4byte gDataPtr_08E71718
    .4byte gDataPtr_08E71724
    .4byte gDataPtr_08E71730
    .4byte gDataPtr_08E7173C
    .4byte gDataPtr_08E71748
    .4byte gDataPtr_08E71754
    .4byte gDataPtr_08E71760
    .4byte gDataPtr_08E7176C
    .4byte gDataPtr_08E71778
    .4byte gDataPtr_08E71784
    .4byte gDataPtr_08E77360
    .4byte gDataPtr_08E7736C
    .4byte gDataPtr_08E77378
    .4byte gDataPtr_08E77384
    .4byte gDataPtr_08E77390
    .4byte gDataPtr_08E7739C
    .4byte gDataPtr_08E773A8
    .4byte gDataPtr_08E773B4
    .4byte gDataPtr_08E773C0
    .4byte gDataPtr_08E773CC
    .4byte gDataPtr_08E773D8
    .4byte gDataPtr_08E773E4
    .4byte gDataPtr_08E773F0
    .4byte gDataPtr_08E773FC
    .4byte gDataPtr_08E77408
    .4byte gDataPtr_08E77414
    .4byte gDataPtr_08E77420
    .4byte gDataPtr_08E7742C
    .4byte gDataPtr_08E77438
    .4byte gDataPtr_08E77444
    .4byte gDataPtr_08E77450
    .4byte gDataPtr_08E7745C
    .4byte gDataPtr_08E77468
    .4byte gDataPtr_08E77474
    .4byte gDataPtr_08E77480
    .4byte gDataPtr_08E7748C
    .4byte gDataPtr_08E77498
    .4byte gDataPtr_08E774A4
    .4byte gDataPtr_08E774B0
    .4byte gDataPtr_08E774BC
    .4byte gDataPtr_08E774C8
    .4byte gDataPtr_08E774D4
    .4byte gDataPtr_08E774E0
    .4byte gDataPtr_08E774EC
    .4byte gDataPtr_08E774F8
    .4byte gDataPtr_08E77504
    .4byte gDataPtr_08E77510
    .4byte gDataPtr_08E7751C
    .4byte gDataPtr_08E77528
    .4byte gDataPtr_08E77534
    .4byte gDataPtr_08E77540
    .4byte gDataPtr_08E7754C
    .4byte gDataPtr_08E77558
    .4byte gDataPtr_08E77564
    .4byte gDataPtr_08E77570
    .4byte gDataPtr_08E7757C
    .4byte gDataPtr_08E77588
    .4byte gDataPtr_08E77594
    .4byte gDataPtr_08E775A0
    .4byte gDataPtr_08E775AC
    .4byte gDataPtr_08E775B8
    .4byte gDataPtr_08E775C4
    .4byte gDataPtr_08E775D0
    .4byte gDataPtr_08E775DC
    .4byte gDataPtr_08E7A458
    .4byte gDataPtr_08E7A464
    .4byte gDataPtr_08E7A470
    .4byte gDataPtr_08E7A47C
    .4byte gDataPtr_08E7A488
    .4byte gDataPtr_08E7A494
    .4byte gDataPtr_08E7A4A0
    .4byte gDataPtr_08E7A4AC
    .4byte gDataPtr_08E7A4B8
    .4byte gDataPtr_08E7A4C4
    .4byte gDataPtr_08E7A4D0
    .4byte gDataPtr_08E7A4DC
    .4byte gDataPtr_08E7A4E8
    .4byte gDataPtr_08E7A4F4
    .4byte gDataPtr_08E7A500
    .4byte gDataPtr_08E7A50C
    .4byte gDataPtr_08E7A518
    .4byte gDataPtr_08E7A524
    .4byte gDataPtr_08E7A530
    .4byte gDataPtr_08E7A53C
    .4byte gDataPtr_08E7A548
    .4byte gDataPtr_08E7A554
    .4byte gDataPtr_08E7A560
    .4byte gDataPtr_08E7A56C
    .4byte gDataPtr_08E7A578
    .4byte gDataPtr_08E7A584
    .4byte gDataPtr_08E7A590
    .4byte gDataPtr_08E7A59C
    .4byte gDataPtr_08E7A5A8
    .4byte gDataPtr_08E7A5B4
    .4byte gDataPtr_08E7A5C0
    .4byte gDataPtr_08E7A5CC
    .4byte gDataPtr_08E7A5D8
    .4byte gDataPtr_08E7A5E4
    .4byte gDataPtr_08E7A5F0
    .4byte gDataPtr_08E7A5FC
    .4byte gDataPtr_08E7A608
    .4byte gDataPtr_08E7A614
    .4byte gDataPtr_08E7A620
    .4byte gDataPtr_08E7DCD8
    .4byte gDataPtr_08E7DCE4
    .4byte gDataPtr_08E7DCF0
    .4byte gDataPtr_08E7DCFC
    .4byte gDataPtr_08E7DD08
    .4byte gDataPtr_08E7DD14
    .4byte gDataPtr_08E7DD20
    .4byte gDataPtr_08E7DD2C
    .4byte gDataPtr_08E7DD38
    .4byte gDataPtr_08E7DD44
    .4byte gDataPtr_08E7DD50
    .4byte gDataPtr_08E7DD5C
    .4byte gDataPtr_08E7DD68
    .4byte gDataPtr_08E7DD74
    .4byte gDataPtr_08E7DD80
    .4byte gDataPtr_08E7DD8C
    .4byte gDataPtr_08E7DD98
    .4byte gDataPtr_08E7DDA4
    .4byte gDataPtr_08E7DDB0
    .4byte gDataPtr_08E7DDBC
    .4byte gDataPtr_08E7DDC8
    .4byte gDataPtr_08E7DDD4
    .4byte gDataPtr_08E7DDE0
    .4byte gDataPtr_08E7DDEC
    .4byte gDataPtr_08E7DDF8
    .4byte gDataPtr_08E7DE04
    .4byte gDataPtr_08E7DE10
    .4byte gDataPtr_08E7DE1C
    .4byte gDataPtr_08E7DE28
    .4byte gDataPtr_08E7DE34
    .4byte gDataPtr_08E7DE40
    .4byte gDataPtr_08E7DE4C
    .4byte gDataPtr_08E7DE58
    .4byte gDataPtr_08E7DE64
    .4byte gDataPtr_08E7DE70
    .4byte gDataPtr_08E7DE7C
    .4byte gDataPtr_08E7DE88
    .4byte gDataPtr_08E7DE94
    .4byte gDataPtr_08E7DEA0
    .4byte gDataPtr_08E7DEAC
    .4byte gDataPtr_08E7DEB8
    .4byte gDataPtr_08E7DEC4
    .4byte gDataPtr_08E7DED0
    .4byte gDataPtr_08E7DEDC
    .4byte gDataPtr_08E7DEE8
    .4byte gDataPtr_08E7DEF4
    .4byte gDataPtr_08E7DF00
    .4byte gDataPtr_08E7DF0C
    .4byte gDataPtr_08E7DF18
    .4byte gDataPtr_08E7DF24
    .4byte gDataPtr_08E7DF30
    .4byte gDataPtr_08E7DF3C
    .4byte gDataPtr_08E7DF48
    .4byte gDataPtr_08E7DF54
    .4byte gDataPtr_08E7DF60
    .4byte gDataPtr_08E7DF6C
    .4byte gDataPtr_08E7DF78
    .4byte gDataPtr_08E7DF84
    .4byte gDataPtr_08E7DF90
    .4byte gDataPtr_08E7DF9C
    .4byte gDataPtr_08E7DFA8
    .4byte gDataPtr_08E7DFB4
    .4byte gDataPtr_08E7DFC0
    .4byte gDataPtr_08E7DFCC
    .4byte gDataPtr_08E7DFD8
    .4byte gDataPtr_08E7DFE4
    .4byte gDataPtr_08E7DFF0
    .4byte gDataPtr_08E7DFFC
    .4byte gDataPtr_08E7E008
    .4byte gDataPtr_08E7E014
    .4byte gDataPtr_08E7E020
    .4byte gDataPtr_08E7E02C
    .4byte gDataPtr_08E7E038
    .4byte gDataPtr_08E7E044
    .4byte gDataPtr_08E7E050
    .4byte gDataPtr_08E7E05C
    .4byte gDataPtr_08E7E068
    .4byte gDataPtr_08E7E074
    .4byte gDataPtr_08E7E080
    .4byte gDataPtr_08E7F10C
    .4byte gDataPtr_08E7F118
    .4byte gDataPtr_08E7F124
    .4byte gDataPtr_08E7F130
    .4byte gDataPtr_08E7F13C
    .4byte gDataPtr_08E7F148
    .4byte gDataPtr_08E7F154
    .4byte gDataPtr_08E7F160
    .4byte gDataPtr_08E7F16C
    .4byte gDataPtr_08E7F178
    .4byte gDataPtr_08E7F184
    .4byte gDataPtr_08E7F190
    .4byte gDataPtr_08E7F19C
    .4byte gDataPtr_08E7F1A8
    .4byte gDataPtr_08E7F1B4
    .4byte gDataPtr_08E80A18
    .4byte gDataPtr_08E80A24
    .4byte gDataPtr_08E80A30
    .4byte gDataPtr_08E80A3C
    .4byte gDataPtr_08E80A48
    .4byte gDataPtr_08E80A54
    .4byte gDataPtr_08E80A60
    .4byte gDataPtr_08E80A6C
    .4byte gDataPtr_08E80A78
    .4byte gDataPtr_08E80A84
    .4byte gDataPtr_08E80A90
    .4byte gDataPtr_08E80A9C
    .4byte gDataPtr_08E80AA8
    .4byte gDataPtr_08E80AB4
    .4byte gDataPtr_08E80AC0
    .4byte gDataPtr_08E80ACC
    .4byte gDataPtr_08E80AD8
    .4byte gDataPtr_08E80AE4
    .4byte gDataPtr_08E80AF0
    .4byte gDataPtr_08E80AFC
    .4byte gDataPtr_08E80B08
    .4byte gDataPtr_08E80B14
    .4byte gDataPtr_08E80B20
    .4byte gDataPtr_08E80B2C
    .4byte gDataPtr_08E80B38
    .4byte gDataPtr_08E80B44
    .4byte gDataPtr_08E80B50
    .4byte gDataPtr_08E80B5C
    .4byte gDataPtr_08E83A78
    .4byte gDataPtr_08E83A84
    .4byte gDataPtr_08E83A90
    .4byte gDataPtr_08E83A9C
    .4byte gDataPtr_08E83AA8
    .4byte gDataPtr_08E83AB4
    .4byte gDataPtr_08E83AC0
    .4byte gDataPtr_08E83ACC
    .4byte gDataPtr_08E83AD8
    .4byte gDataPtr_08E83AE4
    .4byte gDataPtr_08E83AF0
    .4byte gDataPtr_08E83AFC
    .4byte gDataPtr_08E83B08
    .4byte gDataPtr_08E83B14
    .4byte gDataPtr_08E83B20
    .4byte gDataPtr_08E83B2C
    .4byte gDataPtr_08E83B38
    .4byte gDataPtr_08E83B44
    .4byte gDataPtr_08E84F30
    .4byte gDataPtr_08E84F3C
    .4byte gDataPtr_08E84F48
    .4byte gDataPtr_08E84F54
    .4byte gDataPtr_08E84F60
    .4byte gDataPtr_08E84F6C
    .4byte gDataPtr_08E84F78
    .4byte gDataPtr_08E84F84
    .4byte gDataPtr_08E84F90
    .4byte gDataPtr_08E84F9C
    .4byte gDataPtr_08E84FA8
    .4byte gDataPtr_08E84FB4
    .4byte gDataPtr_08E84FC0
    .4byte gDataPtr_08E84FCC
    .4byte gDataPtr_08E84FD8
    .4byte gDataPtr_08E84FE4
    .4byte gDataPtr_08E84FF0
    .4byte gDataPtr_08E86324
    .4byte gDataPtr_08E86330
    .4byte gDataPtr_08E8633C
    .4byte gDataPtr_08E86348
    .4byte gDataPtr_08E86354
    .4byte gDataPtr_08E86360
    .4byte gDataPtr_08E8636C
    .4byte gDataPtr_08E86378
    .4byte gDataPtr_08E86384
    .4byte gDataPtr_08E86390
    .4byte gDataPtr_08E8639C
    .4byte gDataPtr_08E863A8
    .4byte gDataPtr_08E863B4
    .4byte gDataPtr_08E863C0
    .4byte gDataPtr_08E863CC
    .4byte gDataPtr_08E863D8
    .4byte gDataPtr_08E863E4
    .4byte gDataPtr_08E863F0
    .4byte gDataPtr_08E863FC
    .4byte gDataPtr_08E8CAB0
    .4byte gDataPtr_08E8CABC
    .4byte gDataPtr_08E8CAC8
    .4byte gDataPtr_08E8CAD4
    .4byte gDataPtr_08E8CAE0
    .4byte gDataPtr_08E8CAEC
    .4byte gDataPtr_08E8CAF8
    .4byte gDataPtr_08E8CB04
    .4byte gDataPtr_08E8CB10
    .4byte gDataPtr_08E8CB1C
    .4byte gDataPtr_08E8CB28
    .4byte gDataPtr_08E8CB34
    .4byte gDataPtr_08E8CB40
    .4byte gDataPtr_08E8CB4C
    .4byte gDataPtr_08E8CB58
    .4byte gDataPtr_08E8CB64
    .4byte gDataPtr_08E8CB70
    .4byte gDataPtr_08E8CB7C
    .4byte gDataPtr_08E8CB88
    .4byte gDataPtr_08E8CB94
    .4byte gDataPtr_08E8CBA0
    .4byte gDataPtr_08E8CBAC
    .4byte gDataPtr_08E8CBB8
    .4byte gDataPtr_08E8CBC4
    .4byte gDataPtr_08E8CBD0
    .4byte gDataPtr_08E8CBDC
    .4byte gDataPtr_08E8CBE8
    .4byte gDataPtr_08E8CBF4
    .4byte gDataPtr_08E8CC00
    .4byte gDataPtr_08E95294
    .4byte gDataPtr_08E952A0
    .4byte gDataPtr_08E952AC
    .4byte gDataPtr_08E952B8
    .4byte gDataPtr_08E952C4
    .4byte gDataPtr_08E952D0
    .4byte gDataPtr_08E952DC
    .4byte gDataPtr_08E952E8
    .4byte gDataPtr_08E952F4
    .4byte gDataPtr_08E95300
    .4byte gDataPtr_08E9530C
    .4byte gDataPtr_08E95318
    .4byte gDataPtr_08E95324
    .4byte gDataPtr_08E95330
    .4byte gDataPtr_08E9533C
    .4byte gDataPtr_08E95348
    .4byte gDataPtr_08E95354
    .4byte gDataPtr_08E95360
    .4byte gDataPtr_08E9536C
    .4byte gDataPtr_08E95378
    .4byte gDataPtr_08E95384
    .4byte gDataPtr_08E95390
    .4byte gDataPtr_08E9539C
    .4byte gDataPtr_08E953A8
    .4byte gDataPtr_08E953B4
    .4byte gDataPtr_08E953C0
    .4byte gDataPtr_08E953CC
    .4byte gDataPtr_08E953D8
    .4byte gDataPtr_08E953E4
    .4byte gDataPtr_08E953F0
    .4byte gDataPtr_08E953FC
    .4byte gDataPtr_08E95408
    .4byte gDataPtr_08E95414
    .4byte gDataPtr_08E95420
    .4byte gDataPtr_08E9542C
    .4byte gDataPtr_08E95438
    .4byte gDataPtr_08E95444
    .4byte gDataPtr_08E95450
    .4byte gDataPtr_08E9545C
    .4byte gDataPtr_08E95468
    .4byte gDataPtr_08E95474
    .4byte gDataPtr_08E95480
    .4byte gDataPtr_08E9548C
    .4byte gDataPtr_08E95498
    .4byte gDataPtr_08E98144
    .4byte gDataPtr_08E98150
    .4byte gDataPtr_08E9815C
    .4byte gDataPtr_08E98168
    .4byte gDataPtr_08E98174
    .4byte gDataPtr_08E98180
    .4byte gDataPtr_08E9818C
    .4byte gDataPtr_08E98198
    .4byte gDataPtr_08E981A4
    .4byte gDataPtr_08E981B0
    .4byte gDataPtr_08E981BC
    .4byte gDataPtr_08E981C8
    .4byte gDataPtr_08E981D4
    .4byte gDataPtr_08E981E0
    .4byte gDataPtr_08E981EC
    .4byte gDataPtr_08E981F8
    .4byte gDataPtr_08E98204
    .4byte gDataPtr_08E98210
    .4byte gDataPtr_08E9821C
    .4byte gDataPtr_08E98228
    .4byte gDataPtr_08E98234
    .4byte gDataPtr_08E98240
    .4byte gDataPtr_08E99588
    .4byte gDataPtr_08E99594
    .4byte gDataPtr_08E995A0
    .4byte gDataPtr_08E995AC
    .4byte gDataPtr_08E995B8
    .4byte gDataPtr_08E995C4
    .4byte gDataPtr_08E995D0
    .4byte gDataPtr_08E995DC
    .4byte gDataPtr_08E995E8
    .4byte gDataPtr_08E995F4
    .4byte gDataPtr_08E99600
    .4byte gDataPtr_08E9960C
    .4byte gDataPtr_08E99618
    .4byte gDataPtr_08EA3B78
    .4byte gDataPtr_08EA3B84
    .4byte gDataPtr_08EA3B90
    .4byte gDataPtr_08EA3B9C
    .4byte gDataPtr_08EA3BA8
    .4byte gDataPtr_08EA3BB4
    .4byte gDataPtr_08EA3BC0
    .4byte gDataPtr_08EA3BCC
    .4byte gDataPtr_08EA3BD8
    .4byte gDataPtr_08EA3BE4
    .4byte gDataPtr_08EA3BF0
    .4byte gDataPtr_08EA3BFC
    .4byte gDataPtr_08EA3C08
    .4byte gDataPtr_08EA3C14
    .4byte gDataPtr_08EA3C20
    .4byte gDataPtr_08EA3C2C
    .4byte gDataPtr_08EA3C38
    .4byte gDataPtr_08EA3C44
    .4byte gDataPtr_08EA3C50
    .4byte gDataPtr_08EA3C5C
    .4byte gDataPtr_08EA3C68
    .4byte gDataPtr_08EA3C74
    .4byte gDataPtr_08EA3C80
    .4byte gDataPtr_08EA3C8C
    .4byte gDataPtr_08EA3C98
    .4byte gDataPtr_08EA3CA4
    .4byte gDataPtr_08EA3CB0
    .4byte gDataPtr_08EA3CBC
    .4byte gDataPtr_08EA3CC8
    .4byte gDataPtr_08EA3CD4
    .4byte gDataPtr_08EA3CE0
    .4byte gDataPtr_08EA3CEC
    .4byte gDataPtr_08EA3CF8
    .4byte gDataPtr_08EA3D04
    .4byte gDataPtr_08EA3D10
    .4byte gDataPtr_08EA3D1C
    .4byte gDataPtr_08EA3D28
    .4byte gDataPtr_08EA3D34
    .4byte gDataPtr_08EA3D40
    .4byte gDataPtr_08EA3D4C
    .4byte gDataPtr_08EA3D58
    .4byte gDataPtr_08EA3D64
    .4byte gDataPtr_08EA3D70
    .4byte gDataPtr_08EA3D7C
    .4byte gDataPtr_08EA3D88
    .4byte gDataPtr_08EA3D94
    .4byte gDataPtr_08EA3DA0
    .4byte gDataPtr_08EA3DAC
    .4byte gDataPtr_08EA3DB8
    .4byte gDataPtr_08EA3DC4
    .4byte gDataPtr_08EA3DD0
    .4byte gDataPtr_08EA3DDC
    .4byte gDataPtr_08EA3DE8
    .4byte gDataPtr_08EA3DF4
    .4byte gDataPtr_08EA3E00
    .4byte gDataPtr_08EA3E0C
    .4byte gDataPtr_08EA3E18
    .4byte gDataPtr_08EA3E24
    .4byte gDataPtr_08EA3E30
    .4byte gDataPtr_08EA3E3C
    .4byte gDataPtr_08EA3E48
    .4byte gDataPtr_08EA3E54
    .4byte gDataPtr_08EA3E60
    .4byte gDataPtr_08EA3E6C
    .4byte gDataPtr_08EA4F1C
    .4byte gDataPtr_08EA4F28
    .4byte gDataPtr_08EA4F34
    .4byte gDataPtr_08EA4F40
    .4byte gDataPtr_08EA4F4C
    .4byte gDataPtr_08EA4F58
    .4byte gDataPtr_08EA4F64
    .4byte gDataPtr_08EA4F70
    .4byte gDataPtr_08EA4F7C
    .4byte gDataPtr_08EA69A4
    .4byte gDataPtr_08EA69B0
    .4byte gDataPtr_08EA69BC
    .4byte gDataPtr_08EA69C8
    .4byte gDataPtr_08EA69D4
    .4byte gDataPtr_08EA69E0
    .4byte gDataPtr_08EA69EC
    .4byte gDataPtr_08EA69F8
    .4byte gDataPtr_08EAC864
    .4byte gDataPtr_08EAC870
    .4byte gDataPtr_08EAC87C
    .4byte gDataPtr_08EAC888
    .4byte gDataPtr_08EAC894
    .4byte gDataPtr_08EAC8A0
    .4byte gDataPtr_08EAC8AC
    .4byte gDataPtr_08EAC8B8
    .4byte gDataPtr_08EAC8C4
    .4byte gDataPtr_08EAC8D0
    .4byte gDataPtr_08EAC8DC
    .4byte gDataPtr_08EAC8E8
    .4byte gDataPtr_08EAC8F4
    .4byte gDataPtr_08EAC900
    .4byte gDataPtr_08EAC90C
    .4byte gDataPtr_08EAC918
    .4byte gDataPtr_08EAC924
    .4byte gDataPtr_08EAC930
    .4byte gDataPtr_08EAC93C
    .4byte gDataPtr_08EAC948
    .4byte gDataPtr_08EAC954
    .4byte gDataPtr_08EAC960
    .4byte gDataPtr_08EAC96C
    .4byte gDataPtr_08EAC978
    .4byte gDataPtr_08EAC984
    .4byte gDataPtr_08EAC990
    .4byte gDataPtr_08EAC99C
    .4byte gDataPtr_08EAC9A8
    .4byte gDataPtr_08EAC9B4
    .4byte gDataPtr_08EAC9C0
    .4byte gDataPtr_08EAC9CC
    .4byte gDataPtr_08EAC9D8
    .4byte gDataPtr_08EAD9EC
    .4byte gDataPtr_08EAD9F8
    .4byte gDataPtr_08EADA04
    .4byte gDataPtr_08EADA10
    .4byte gDataPtr_08EADA1C
    .4byte gDataPtr_08EADA28
    .4byte gDataPtr_08EADA34
    .4byte gDataPtr_08EADA40
    .4byte gDataPtr_08EB4258
    .4byte gDataPtr_08EB4264
    .4byte gDataPtr_08EB4270
    .4byte gDataPtr_08EB427C
    .4byte gDataPtr_08EB4288
    .4byte gDataPtr_08EB4294
    .4byte gDataPtr_08EB42A0
    .4byte gDataPtr_08EB42AC
    .4byte gDataPtr_08EB42B8
    .4byte gDataPtr_08EB42C4
    .4byte gDataPtr_08EB42D0
    .4byte gDataPtr_08EB42DC
    .4byte gDataPtr_08EB42E8
    .4byte gDataPtr_08EB42F4
    .4byte gDataPtr_08EB4300
    .4byte gDataPtr_08EB430C
    .4byte gDataPtr_08EB4318
    .4byte gDataPtr_08EB4324
    .4byte gDataPtr_08EB4330
    .4byte gDataPtr_08EB433C
    .4byte gDataPtr_08EB4348
    .4byte gDataPtr_08EB4354
    .4byte gDataPtr_08EB4360
    .4byte gDataPtr_08EB436C
    .4byte gDataPtr_08EB4378
    .4byte gDataPtr_08EB4384
    .4byte gDataPtr_08EB4390
    .4byte gDataPtr_08EB439C
    .4byte gDataPtr_08EB43A8
    .4byte gDataPtr_08EB43B4
    .4byte gDataPtr_08EB43C0
    .4byte gDataPtr_08EB43CC
    .4byte gDataPtr_08EB43D8
    .4byte gDataPtr_08EB8FC4
    .4byte gDataPtr_08EB8FD0
    .4byte gDataPtr_08EB8FDC
    .4byte gDataPtr_08EB8FE8
    .4byte gDataPtr_08EB8FF4
    .4byte gDataPtr_08EB9000
    .4byte gDataPtr_08EB900C
    .4byte gDataPtr_08EB9018
    .4byte gDataPtr_08EB9024
    .4byte gDataPtr_08EB9030
    .4byte gDataPtr_08EB903C
    .4byte gDataPtr_08EB9048
    .4byte gDataPtr_08EB9054
    .4byte gDataPtr_08EB9060
    .4byte gDataPtr_08EB906C
    .4byte gDataPtr_08EB9078
    .4byte gDataPtr_08EB9084
    .4byte gDataPtr_08EB9090
    .4byte gDataPtr_08EB909C
    .4byte gDataPtr_08EB90A8
    .4byte gDataPtr_08EB90B4
    .4byte gDataPtr_08EB90C0
    .4byte gDataPtr_08EB90CC
    .4byte gDataPtr_08EB90D8
    .4byte gDataPtr_08EB90E4
    .4byte gDataPtr_08EB90F0
    .4byte gDataPtr_08EB90FC
    .4byte gDataPtr_08EB9108
    .4byte gDataPtr_08EB9114
    .4byte gDataPtr_08EB9120
    .4byte gDataPtr_08EB912C
    .4byte gDataPtr_08EB9138
    .4byte gDataPtr_08EB9144
    .4byte gDataPtr_08EB9150
    .4byte gDataPtr_08EB915C
    .4byte gDataPtr_08EB9168
    .4byte gDataPtr_08EBEACC
    .4byte gDataPtr_08EBEAD8
    .4byte gDataPtr_08EBEAE4
    .4byte gDataPtr_08EBEAF0
    .4byte gDataPtr_08EBEAFC
    .4byte gDataPtr_08EBEB08
    .4byte gDataPtr_08EBEB14
    .4byte gDataPtr_08EBEB20
    .4byte gDataPtr_08EBEB2C
    .4byte gDataPtr_08EBEB38
    .4byte gDataPtr_08EBEB44
    .4byte gDataPtr_08EBEB50
    .4byte gDataPtr_08EBEB5C
    .4byte gDataPtr_08EBEB68
    .4byte gDataPtr_08EBEB74
    .4byte gDataPtr_08EBEB80
    .4byte gDataPtr_08EBEB8C
    .4byte gDataPtr_08EBEB98
    .4byte gDataPtr_08EBEBA4
    .4byte gDataPtr_08EBEBB0
    .4byte gDataPtr_08EBEBBC
    .4byte gDataPtr_08EBEBC8
    .4byte gDataPtr_08EBEBD4
    .4byte gDataPtr_08EBEBE0
    .4byte gDataPtr_08EBEBEC
    .4byte gDataPtr_08EBEBF8
    .4byte gDataPtr_08EBEC04
    .4byte gDataPtr_08EBEC10
    .4byte gDataPtr_08EBEC1C
    .4byte gDataPtr_08EBEC28
    .4byte gDataPtr_08EBEC34
    .4byte gDataPtr_08EBEC40
    .4byte gDataPtr_08EBEC4C
    .4byte gDataPtr_08EBEC58
    .4byte gDataPtr_08EC2524
    .4byte gDataPtr_08EC2530
    .4byte gDataPtr_08EC253C
    .4byte gDataPtr_08EC2548
    .4byte gDataPtr_08EC2554
    .4byte gDataPtr_08EC2560
    .4byte gDataPtr_08EC256C
    .4byte gDataPtr_08EC2578
    .4byte gDataPtr_08EC2584
    .4byte gDataPtr_08EC2590
    .4byte gDataPtr_08EC259C
    .4byte gDataPtr_08EC25A8
    .4byte gDataPtr_08EC25B4
    .4byte gDataPtr_08EC25C0
    .4byte gDataPtr_08EC25CC
    .4byte gDataPtr_08EC25D8
    .4byte gDataPtr_08EC25E4
    .4byte gDataPtr_08EC25F0
    .4byte gDataPtr_08EC25FC
    .4byte gDataPtr_08EC2608
    .4byte gDataPtr_08EC2614
    .4byte gDataPtr_08EC2620
    .4byte gDataPtr_08EC262C
    .4byte gDataPtr_08EC2638
    .4byte gDataPtr_08EC2644
    .4byte gDataPtr_08EC2650
    .4byte gDataPtr_08EC265C
    .4byte gDataPtr_08EC2668
    .4byte gDataPtr_08EC2674
    .4byte gDataPtr_08EC2680
    .4byte gDataPtr_08EC268C
    .4byte gDataPtr_08EC2698
    .4byte gDataPtr_08EC26A4
    .4byte gDataPtr_08EC26B0
    .4byte gDataPtr_08EC26BC
    .4byte gDataPtr_08EC26C8
    .4byte gDataPtr_08EC62A8
    .4byte gDataPtr_08EC62B4
    .4byte gDataPtr_08EC62C0
    .4byte gDataPtr_08EC62CC
    .4byte gDataPtr_08EC62D8
    .4byte gDataPtr_08EC62E4
    .4byte gDataPtr_08EC62F0
    .4byte gDataPtr_08EC62FC
    .4byte gDataPtr_08EC6308
    .4byte gDataPtr_08EC6314
    .4byte gDataPtr_08EC6320
    .4byte gDataPtr_08EC632C
    .4byte gDataPtr_08EC6338
    .4byte gDataPtr_08EC6344
    .4byte gDataPtr_08EC6350
    .4byte gDataPtr_08EC635C
    .4byte gDataPtr_08EC6368
    .4byte gDataPtr_08EC6374
    .4byte gDataPtr_08EC6380
    .4byte gDataPtr_08EC638C
    .4byte gDataPtr_08EC6398
    .4byte gDataPtr_08EC63A4
    .4byte gDataPtr_08EC63B0
    .4byte gDataPtr_08EC63BC
    .4byte gDataPtr_08EC63C8
    .4byte gDataPtr_08EC63D4
    .4byte gDataPtr_08EC63E0
    .4byte gDataPtr_08EC63EC
    .4byte gDataPtr_08EC9C0C
    .4byte gDataPtr_08EC9C18
    .4byte gDataPtr_08EC9C24
    .4byte gDataPtr_08EC9C30
    .4byte gDataPtr_08EC9C3C
    .4byte gDataPtr_08EC9C48
    .4byte gDataPtr_08EC9C54
    .4byte gDataPtr_08EC9C60
    .4byte gDataPtr_08EC9C6C
    .4byte gDataPtr_08EC9C78
    .4byte gDataPtr_08EC9C84
    .4byte gDataPtr_08EC9C90
    .4byte gDataPtr_08EC9C9C
    .4byte gDataPtr_08EC9CA8
    .4byte gDataPtr_08EC9CB4
    .4byte gDataPtr_08ECD7D8
    .4byte gDataPtr_08ECD7E4
    .4byte gDataPtr_08ECD7F0
    .4byte gDataPtr_08ECD7FC
    .4byte gDataPtr_08ECD808
    .4byte gDataPtr_08ECD814
    .4byte gDataPtr_08ECD820
    .4byte gDataPtr_08ECD82C
    .4byte gDataPtr_08ECD838
    .4byte gDataPtr_08ECD844
    .4byte gDataPtr_08ECD850
    .4byte gDataPtr_08ECD85C
    .4byte gDataPtr_08ECD868
    .4byte gDataPtr_08ECD874
    .4byte gDataPtr_08ECD880
    .4byte gDataPtr_08ECD88C
    .4byte gDataPtr_08ECD898
    .4byte gDataPtr_08ECD8A4
    .4byte gDataPtr_08ECD8B0
    .4byte gDataPtr_08ECD8BC
    .4byte gDataPtr_08ECD8C8
    .4byte gDataPtr_08ED1640
    .4byte gDataPtr_08ED164C
    .4byte gDataPtr_08ED1658
    .4byte gDataPtr_08ED1664
    .4byte gDataPtr_08ED1670
    .4byte gDataPtr_08ED167C
    .4byte gDataPtr_08ED1688
    .4byte gDataPtr_08ED1694
    .4byte gDataPtr_08ED16A0
    .4byte gDataPtr_08ED16AC
    .4byte gDataPtr_08ED16B8
    .4byte gDataPtr_08ED16C4
    .4byte gDataPtr_08ED16D0
    .4byte gDataPtr_08ED16DC
    .4byte gDataPtr_08ED16E8
    .4byte gDataPtr_08ED16F4
    .4byte gDataPtr_08ED1700
    .4byte gDataPtr_08ED170C
    .4byte gDataPtr_08ED1718
    .4byte gDataPtr_08ED1724
    .4byte gDataPtr_08ED1730
    .4byte gDataPtr_08ED173C
    .4byte gDataPtr_08ED1748
    .4byte gDataPtr_08ED1754
    .4byte gDataPtr_08ED1760
    .4byte gDataPtr_08ED176C
    .4byte gDataPtr_08ED1778
    .4byte gDataPtr_08ED1784
    .4byte gDataPtr_08ED1790
    .4byte gDataPtr_08ED4A80
    .4byte gDataPtr_08ED4A8C
    .4byte gDataPtr_08ED4A98
    .4byte gDataPtr_08ED4AA4
    .4byte gDataPtr_08ED4AB0
    .4byte gDataPtr_08ED4ABC
    .4byte gDataPtr_08ED4AC8
    .4byte gDataPtr_08ED4AD4
    .4byte gDataPtr_08ED4AE0
    .4byte gDataPtr_08ED4AEC
    .4byte gDataPtr_08ED4AF8
    .4byte gDataPtr_08ED4B04
    .4byte gDataPtr_08ED4B10
    .4byte gDataPtr_08ED4B1C
    .4byte gDataPtr_08ED4B28
    .4byte gDataPtr_08ED4B34
    .4byte gDataPtr_08ED4B40
    .4byte gDataPtr_08ED4B4C
    .4byte gDataPtr_08ED55F0
    .4byte gDataPtr_08ED55FC
    .4byte gDataPtr_08ED5608
    .4byte gDataPtr_08ED7BDC
    .4byte gDataPtr_08ED7BE8
    .4byte gDataPtr_08ED7BF4
    .4byte gDataPtr_08ED7C00
    .4byte gDataPtr_08ED7C0C
    .4byte gDataPtr_08ED7C18
    .4byte gDataPtr_08ED7C24
    .4byte gDataPtr_08ED7C30
    .4byte gDataPtr_08ED7C3C
    .4byte gDataPtr_08ED7C48
    .4byte gDataPtr_08ED7C54
    .4byte gDataPtr_08ED7C60
    .4byte gDataPtr_08ED7C6C
    .4byte gDataPtr_08ED7C78
    .4byte gDataPtr_08ED7C84
    .4byte gDataPtr_08ED7C90
    .4byte gDataPtr_08ED7C9C
    .4byte gDataPtr_08ED7CA8
    .4byte gDataPtr_08ED7CB4
    .4byte gDataPtr_08ED7CC0
    .4byte gDataPtr_08ED7CCC
    .4byte gDataPtr_08ED7CD8
    .4byte gDataPtr_08ED7CE4
    .4byte gDataPtr_08ED7CF0
    .4byte gDataPtr_08ED9D70
    .4byte gDataPtr_08ED9D7C
    .4byte gDataPtr_08ED9D88
    .4byte gDataPtr_08ED9D94
    .4byte gDataPtr_08ED9DA0
    .4byte gDataPtr_08ED9DAC
    .4byte gDataPtr_08ED9DB8
    .4byte gDataPtr_08ED9DC4
    .4byte gDataPtr_08ED9DD0
    .4byte gDataPtr_08ED9DDC
    .4byte gDataPtr_08ED9DE8
    .4byte gDataPtr_08ED9DF4
    .4byte gDataPtr_08ED9E00
    .4byte gDataPtr_08ED9E0C
    .4byte gDataPtr_08ED9E18
    .4byte gDataPtr_08ED9E24
    .4byte gDataPtr_08ED9E30
    .4byte gDataPtr_08ED9E3C
    .4byte gDataPtr_08ED9E48
    .4byte gDataPtr_08ED9E54
    .4byte gDataPtr_08ED9E60
    .4byte gDataPtr_08EDA638
    .4byte gDataPtr_08EDA644
    .4byte gDataPtr_08EDA650
    .4byte gDataPtr_08EDA65C
    .4byte gDataPtr_08EDA668
    .4byte gDataPtr_08EDA674
    .4byte gDataPtr_08EDA8AC
    .4byte gDataPtr_08EDA8B8
    .4byte gDataPtr_08EDAAF0
    .4byte gDataPtr_08EDAAFC
    .4byte gDataPtr_08EDAD34
    .4byte gDataPtr_08EDAD40
    .4byte gDataPtr_08EDB06C
    .4byte gDataPtr_08EDB078
    .4byte gDataPtr_08EDB084
    .4byte gDataPtr_08EDB090
    .4byte gDataPtr_08EDE89C
    .4byte gDataPtr_08EDE8A8
    .4byte gDataPtr_08EDE8B4
    .4byte gDataPtr_08EDE8C0
    .4byte gDataPtr_08EDE8CC
    .4byte gDataPtr_08EDE8D8
    .4byte gDataPtr_08EDE8E4
    .4byte gDataPtr_08EDE8F0
    .4byte gDataPtr_08EDE8FC
    .4byte gDataPtr_08EDE908
    .4byte gDataPtr_08EDE914
    .4byte gDataPtr_08EDE920
    .4byte gDataPtr_08EDE92C
    .4byte gDataPtr_08EDE938
    .4byte gDataPtr_08EDE944
    .4byte gDataPtr_08EDE950
    .4byte gDataPtr_08EDE95C
    .4byte gDataPtr_08EDE968
    .4byte gDataPtr_08EDE974
    .4byte gDataPtr_08EDE980
    .4byte gDataPtr_08EDE98C
    .4byte gDataPtr_08EDE998
    .4byte gDataPtr_08EDE9A4
    .4byte gDataPtr_08EDE9B0
    .4byte gDataPtr_08EDE9BC
    .4byte gDataPtr_08EDEBD8
    .4byte gDataPtr_08EDEBE4
    .4byte gDataPtr_08EDEBF0
    .4byte gDataPtr_08EE04A0
    .4byte gDataPtr_08EE04AC
    .4byte gDataPtr_08EE04B8
    .4byte gDataPtr_08EE04C4
    .4byte gDataPtr_08EE04D0
    .4byte gDataPtr_08EE04DC
    .4byte gDataPtr_08EE04E8
    .4byte gDataPtr_08EE04F4
    .4byte gDataPtr_08EE0500
    .4byte gDataPtr_08EE050C
    .4byte gDataPtr_08EE0518
    .4byte gDataPtr_08EE0524
    .4byte gDataPtr_08EE0530
    .4byte gDataPtr_08EE3C98
    .4byte gDataPtr_08EE3CA4
    .4byte gDataPtr_08EE3CB0
    .4byte gDataPtr_08EE3CBC
    .4byte gDataPtr_08EE3CC8
    .4byte gDataPtr_08EE3CD4
    .4byte gDataPtr_08EE3CE0
    .4byte gDataPtr_08EE3CEC
    .4byte gDataPtr_08EE3CF8
    .4byte gDataPtr_08EE3D04
    .4byte gDataPtr_08EE3D10
    .4byte gDataPtr_08EE3D1C
    .4byte gDataPtr_08EE3D28
    .4byte gDataPtr_08EE3D34
    .4byte gDataPtr_08EE3D40
    .4byte gDataPtr_08EE3D4C
    .4byte gDataPtr_08EE3D58
    .4byte gDataPtr_08EE3D64
    .4byte gDataPtr_08EE3D70
    .4byte gDataPtr_08EE3D7C
    .4byte gDataPtr_08EE3D88
    .4byte gDataPtr_08EE3D94
    .4byte gDataPtr_08EE3DA0
    .4byte gDataPtr_08EE3DAC
    .4byte gDataPtr_08EE3DB8
    .4byte gDataPtr_08EE3DC4
    .4byte gDataPtr_08EE3DD0
    .4byte gDataPtr_08EE3DDC
    .4byte gDataPtr_08EE3DE8
    .4byte gDataPtr_08EE3DF4
    .4byte gDataPtr_08EE3E00
    .4byte gDataPtr_08EE3E0C
    .4byte gDataPtr_08EE3E18
    .4byte gDataPtr_08EE3E24
    .4byte gDataPtr_08EE3E30
    .4byte gDataPtr_08EE3E3C
    .4byte gDataPtr_08EE3E48
    .4byte gDataPtr_08EE3E54
    .4byte gDataPtr_08EE3E60
    .4byte gDataPtr_08EE3E6C
    .4byte gDataPtr_08EE3E78
    .4byte gDataPtr_08EE3E84
    .4byte gDataPtr_08EE3E90
    .4byte gDataPtr_08EE3E9C
    .4byte gDataPtr_08EE3EA8
    .4byte gDataPtr_08EE3EB4
    .4byte gDataPtr_08EE3EC0
    .4byte gDataPtr_08EE3ECC
    .4byte gDataPtr_08EE3ED8
    .4byte gDataPtr_08EE3EE4
    .4byte gDataPtr_08EE3EF0
    .4byte gDataPtr_08EE3EFC
    .4byte gDataPtr_08EE3F08
    .4byte gDataPtr_08EE3F14
    .4byte gDataPtr_08EE3F20
    .4byte gDataPtr_08EE3F2C
    .4byte gDataPtr_08EE3F38
    .4byte gDataPtr_08EE3F44
    .4byte gDataPtr_08EE3F50
    .4byte gDataPtr_08EE3F5C
    .4byte gDataPtr_08EE3F68
    .4byte gDataPtr_08EE3F74
    .4byte gDataPtr_08EE3F80
    .4byte gDataPtr_08EE3F8C
    .4byte gDataPtr_08EE3F98
    .4byte gDataPtr_08EE3FA4
    .4byte gDataPtr_08EE3FB0
    .4byte gDataPtr_08EE3FBC
    .4byte gDataPtr_08EE3FC8
    .4byte gDataPtr_08EE3FD4
    .4byte gDataPtr_08EE3FE0
    .4byte gDataPtr_08EE3FEC
    .4byte gDataPtr_08EE3FF8
    .4byte gDataPtr_08EE4004
    .4byte gDataPtr_08EE4010
    .4byte gDataPtr_08EE401C
    .4byte gDataPtr_08EE4028
    .4byte gDataPtr_08EE4034
    .4byte gDataPtr_08EE4040
    .4byte gDataPtr_08EE404C
    .4byte gDataPtr_08EE4058
    .4byte gDataPtr_08EE4064
    .4byte gDataPtr_08EE62A0
    .4byte gDataPtr_08EE62AC
    .4byte gDataPtr_08EE62B8
    .4byte gDataPtr_08EE62C4
    .4byte gDataPtr_08EE62D0
    .4byte gDataPtr_08EE62E8
    .4byte gDataPtr_08EE9C24
    .4byte gDataPtr_08EE9C30
    .4byte gDataPtr_08EE9C3C
    .4byte gDataPtr_08EE9C48
    .4byte gDataPtr_08EE9C54
    .4byte gDataPtr_08EE9C60
    .4byte gDataPtr_08EE9C6C
    .4byte gDataPtr_08EE9C78
    .4byte gDataPtr_08EE9C84
    .4byte gDataPtr_08EE9C90
    .4byte gDataPtr_08EF04D4
    .4byte gDataPtr_08EF04E0
    .4byte gDataPtr_08EF04EC
    .4byte gDataPtr_08EF04F8
    .4byte gDataPtr_08EF0504
    .4byte gDataPtr_08EF0510
    .4byte gDataPtr_08EF051C
    .4byte gDataPtr_08EF0528
    .4byte gDataPtr_08EF0534
    .4byte gDataPtr_08EF0540
    .4byte gDataPtr_08EF054C
    .4byte gDataPtr_08EF0558
    .4byte gDataPtr_08EF0564
    .4byte gDataPtr_08EF0570
    .4byte gDataPtr_08EF057C
    .4byte gDataPtr_08EF0588
    .4byte gDataPtr_08EF2F84
    .4byte gDataPtr_08EF2F90
    .4byte gDataPtr_08EF2F9C
    .4byte gDataPtr_08EF2FA8
    .4byte gDataPtr_08EF2FB4
    .4byte gDataPtr_08EF2FC0
    .4byte gDataPtr_08EF2FCC
    .4byte gDataPtr_08EF2FD8
    .4byte gDataPtr_08EF2FE4
    .4byte gDataPtr_08EF2FF0
    .4byte gDataPtr_08EF2FFC
    .4byte gDataPtr_08EF3008
    .4byte gDataPtr_08EF3014
    .4byte gDataPtr_08EF3020
    .4byte gDataPtr_08EF302C
    .4byte gDataPtr_08EF3038
    .4byte gDataPtr_08EF3044
    .4byte gDataPtr_08EF3050
    .4byte gDataPtr_08EF305C
    .4byte gDataPtr_08EF3068
    .4byte gDataPtr_08EF3074
    .4byte gDataPtr_08EF3080
    .4byte gDataPtr_08EF308C
    .4byte gDataPtr_08EF3098
    .4byte gDataPtr_08EF30A4
    .4byte gDataPtr_08EF30B0
    .4byte gDataPtr_08EF30BC
    .4byte gDataPtr_08EFB3F0
    .4byte gDataPtr_08EFB3FC
    .4byte gDataPtr_08EFB408
    .4byte gDataPtr_08EFB414
    .4byte gDataPtr_08EFB420
    .4byte gDataPtr_08EFB42C
    .4byte gDataPtr_08EFB438
    .4byte gDataPtr_08EFB444
    .4byte gDataPtr_08EFB450
    .4byte gDataPtr_08EFB48C
    .4byte gDataPtr_08EFDA58
    .4byte gDataPtr_08EFDA64
    .4byte gDataPtr_08EFDA70
    .4byte gDataPtr_08EFDA7C
    .4byte gDataPtr_08EFDA88
    .4byte gDataPtr_08EFDA94
    .4byte gDataPtr_08EFDAA0
    .4byte gDataPtr_08EFDAAC
    .4byte gDataPtr_08EFDAB8
    .4byte gDataPtr_08EFDAC4
    .4byte gDataPtr_08EFDAD0
    .4byte gDataPtr_08EFDADC
    .4byte gDataPtr_08EFDAE8
    .4byte gDataPtr_08EFDAF4
    .4byte gDataPtr_08F039CC
    .4byte gDataPtr_08F039D8
    .4byte gDataPtr_08F039E4
    .4byte gDataPtr_08F039F0
    .4byte gDataPtr_08F039FC
    .4byte gDataPtr_08F03A08
    .4byte gDataPtr_08F03A14
    .4byte gDataPtr_08F03A20
    .4byte gDataPtr_08F03A2C
    .4byte gDataPtr_08F03A38
    .4byte gDataPtr_08F03A44
    .4byte gDataPtr_08F03A50
    .4byte gDataPtr_08F03A5C
    .4byte gDataPtr_08F03A68
    .4byte gDataPtr_08F03A74
    .4byte gDataPtr_08F03A80
    .4byte gDataPtr_08F03A8C
    .4byte gDataPtr_08F03A98
    .4byte gDataPtr_08F03AA4
    .4byte gDataPtr_08F03AB0
    .4byte gDataPtr_08F03ABC
    .4byte gDataPtr_08F03AC8
    .4byte gDataPtr_08F03AD4
    .4byte gDataPtr_08F04034
    .4byte gNullScript
    .4byte gDataPtr_08F0404C
    .4byte gDataPtr_08F04058
    .4byte gDataPtr_08F04064
    .4byte gDataPtr_08F04070
    .4byte gDataPtr_08F0407C
    .4byte gDataPtr_08F04088
    .4byte gDataPtr_08F04094
    .4byte gDataPtr_08F040A0
    .4byte gDataPtr_08F040AC
    .4byte gDataPtr_08F040B8
    .4byte gDataPtr_08F040C4
    .4byte gDataPtr_08F040D0
    .4byte gDataPtr_08F040DC
    .4byte gDataPtr_08F040E8
    .4byte gDataPtr_08F040F4
    .4byte gDataPtr_08F04100
    .4byte gDataPtr_08F0410C
    .4byte gDataPtr_08F04118
    .4byte gDataPtr_08F04124
    .4byte gDataPtr_08F04130
    .4byte gDataPtr_08F0413C
    .4byte gDataPtr_08F04148
    .4byte gDataPtr_08F04154
    .4byte gDataPtr_08F04160
    .4byte gDataPtr_08F0416C
    .4byte gDataPtr_08F04178
    .4byte gDataPtr_08F04184
    .4byte gDataPtr_08F04190
    .4byte gDataPtr_08F0419C
    .4byte gDataPtr_08F041A8
    .4byte gDataPtr_08F041B4
    .4byte gDataPtr_08F041C0
    .4byte gDataPtr_08F041CC
    .4byte gDataPtr_08F041D8
    .4byte gDataPtr_08F041E4
    .4byte gDataPtr_08F041F0
    .4byte gDataPtr_08F041FC
    .4byte gDataPtr_08F04208
    .4byte gDataPtr_08F04214
    .4byte gDataPtr_08F04220
    .4byte gDataPtr_08F0422C
    .4byte gDataPtr_08F04238
    .4byte gDataPtr_08F04244
    .4byte gDataPtr_08F04250
    .incbin "baserom.gba", 0xF05BD0, 0x15C3C
    .global gCardTextPtrTable
gCardTextPtrTable:
    .incbin "baserom.gba", 0xF1B80C, 0x7CDD4
    .global gCardDescriptionTable
gCardDescriptionTable:
    .incbin "baserom.gba", 0xF985E0, 0x5D7C
    .global gCardEffectTextB
gCardEffectTextB:
    .incbin "baserom.gba", 0xF9E35C, 0x2608
    .global gCardEffectTextA
gCardEffectTextA:
    .incbin "baserom.gba", 0xFA0964, 0x2248
    .global gDuelTextStrings
gDuelTextStrings:
    .incbin "baserom.gba", 0xFA2BAC, 0x68
    .global gMyTurnStrings
gMyTurnStrings:
    .incbin "baserom.gba", 0xFA2C14, 0x5AC
    .global gPortraitTileTable
gPortraitTileTable:
    .incbin "baserom.gba", 0xFA31C0, 0x1A0
    .global gPortraitPaletteTable
gPortraitPaletteTable:
    .incbin "baserom.gba", 0xFA3360, 0x1F8
    .global gTradeAnimTable
gTradeAnimTable:
    .incbin "baserom.gba", 0xFA3558, 0xD8

    .global gCutsceneOamFramesA
gCutsceneOamFramesA:
    .4byte gDataBlock_1862
    .incbin "baserom.gba", 0xFA3634, 0x13C

    .global gCutsceneOamFramesB
gCutsceneOamFramesB:
    .4byte gDataBlock_1863
    .incbin "baserom.gba", 0xFA3774, 0x74

    .global gCutsceneOamFramesC
gCutsceneOamFramesC:
    .4byte gDataBlock_1864
    .incbin "baserom.gba", 0xFA37EC, 0x38

    .global gDataBlock_1939
gDataBlock_1939:
    .incbin "baserom.gba", 0xFA3824, 0x78

    .global gCutsceneSpriteHolder
gCutsceneSpriteHolder:
    .4byte gDataBlock_1919
    .incbin "baserom.gba", 0xFA38A0, 0x4

    .global gDataBlock_1940
gDataBlock_1940:
    .incbin "baserom.gba", 0xFA38A4, 0x8

    .global gCutsceneOamListA
gCutsceneOamListA:
    .4byte gDataBlock_1920
    .incbin "baserom.gba", 0xFA38B0, 0x4

    .global gDataBlock_1941
gDataBlock_1941:
    .incbin "baserom.gba", 0xFA38B4, 0x8

    .global gCutsceneOamListB
gCutsceneOamListB:
    .4byte gDataBlock_1921
    .incbin "baserom.gba", 0xFA38C0, 0x4

    .global gDataBlock_1942
gDataBlock_1942:
    .incbin "baserom.gba", 0xFA38C4, 0x8

    .global gCutsceneOamListC
gCutsceneOamListC:
    .4byte gDataBlock_1922
    .incbin "baserom.gba", 0xFA38D0, 0x4

    .global gDataBlock_1943
gDataBlock_1943:
    .incbin "baserom.gba", 0xFA38D4, 0x8

    .global gDataBlock_1944
gDataBlock_1944:
    .incbin "baserom.gba", 0xFA38DC, 0x8

    .global gDataBlock_1945
gDataBlock_1945:
    .incbin "baserom.gba", 0xFA38E4, 0x8

    .global gDataBlock_1946
gDataBlock_1946:
    .incbin "baserom.gba", 0xFA38EC, 0x8

    .global gDataBlock_1947
gDataBlock_1947:
    .incbin "baserom.gba", 0xFA38F4, 0x8

    .global gDataBlock_1948
gDataBlock_1948:
    .incbin "baserom.gba", 0xFA38FC, 0x8

    .global gCutsceneOamListD
gCutsceneOamListD:
    .4byte gDataBlock_1923
    .4byte gDataBlock_1924
    .4byte gDataBlock_1925
    .4byte gDataBlock_1926
    .4byte gDataBlock_1927
    .4byte gDataBlock_1928
    .4byte 0

    .global gDataBlock_1949
gDataBlock_1949:
    .incbin "baserom.gba", 0xFA3920, 0x8

    .global gDataBlock_1950
gDataBlock_1950:
    .incbin "baserom.gba", 0xFA3928, 0x8

    .global gDataBlock_1951
gDataBlock_1951:
    .incbin "baserom.gba", 0xFA3930, 0x8

    .global gDataBlock_1952
gDataBlock_1952:
    .incbin "baserom.gba", 0xFA3938, 0x8

    .global gDataBlock_1953
gDataBlock_1953:
    .incbin "baserom.gba", 0xFA3940, 0x8

    .global gDataBlock_1954
gDataBlock_1954:
    .incbin "baserom.gba", 0xFA3948, 0x8

    .global gCutsceneOamListE
gCutsceneOamListE:
    .4byte gDataBlock_1929
    .4byte gDataBlock_1930
    .4byte gDataBlock_1931
    .4byte gDataBlock_1932
    .4byte gDataBlock_1933
    .4byte gDataBlock_1934
    .incbin "baserom.gba", 0xFA3968, 0xDC

    .global gCutsceneHolder
gCutsceneHolder:
    .4byte gDataBlock_1935
    .4byte 0

    .global gCutsceneLzTilesC
gCutsceneLzTilesC:
    .4byte gLzTilesC
    .4byte gLzTilesG
    .4byte gDataBlock_1865
    .4byte gDataBlock_1866
    .4byte gDataBlock_1867
    .4byte gDataBlock_1868
    .4byte gDataBlock_1869
    .4byte gDataBlock_1870
    .4byte gDataBlock_1871
    .4byte gDataBlock_1872
    .4byte gDataBlock_1873
    .4byte gDataBlock_1874
    .4byte gLzTilesC

    .global gCutsceneLzTilesB
gCutsceneLzTilesB:
    .4byte gLzTilesB
    .4byte gLzTilesF
    .4byte gDataBlock_1875
    .4byte gDataBlock_1876
    .4byte gDataBlock_1877
    .4byte gDataBlock_1878
    .4byte gDataBlock_1879
    .4byte gDataBlock_1880
    .4byte gDataBlock_1881
    .4byte gDataBlock_1882
    .4byte gDataBlock_1883
    .4byte gDataBlock_1884
    .4byte gLzTilesB

    .global gCutsceneLzTilesA
gCutsceneLzTilesA:
    .4byte gLzTilesA
    .4byte gLzTilesE
    .4byte gDataBlock_1885
    .4byte gDataBlock_1886
    .4byte gDataBlock_1887
    .4byte gDataBlock_1888
    .4byte gDataBlock_1889
    .4byte gDataBlock_1890
    .4byte gDataBlock_1891
    .4byte gLzTilesA

    .global gCutsceneTileRowsC
gCutsceneTileRowsC:
    .4byte gTrunkTileRowsD
    .4byte gRomTileRows_022
    .4byte gDataBlock_1892
    .4byte gDataBlock_1893
    .4byte gDataBlock_1894
    .4byte gDataBlock_1895
    .4byte gDataBlock_1896
    .4byte gDataBlock_1897
    .4byte gDataBlock_1898
    .4byte gDataBlock_1899
    .4byte gDataBlock_1900
    .4byte gDataBlock_1901
    .4byte gTrunkTileRowsD

    .global gCutsceneTileRowsB
gCutsceneTileRowsB:
    .4byte gTrunkTileRowsC
    .4byte gRomTileRows_023
    .4byte gDataBlock_1902
    .4byte gDataBlock_1903
    .4byte gDataBlock_1904
    .4byte gDataBlock_1905
    .4byte gDataBlock_1906
    .4byte gDataBlock_1907
    .4byte gDataBlock_1908
    .4byte gDataBlock_1909
    .4byte gDataBlock_1910
    .4byte gDataBlock_1911
    .4byte gTrunkTileRowsC

    .global gCutsceneTileRowsA
gCutsceneTileRowsA:
    .4byte gTrunkTileRowsB
    .4byte gRomTileRows_027
    .4byte gDataBlock_1912
    .4byte gDataBlock_1913
    .4byte gDataBlock_1914
    .4byte gDataBlock_1915
    .4byte gDataBlock_1916
    .4byte gDataBlock_1917
    .4byte gDataBlock_1918
    .4byte gTrunkTileRowsB
    .incbin "baserom.gba", 0xFA3B6C, 0x208D4
    .global gEffectTileTable
gEffectTileTable:
    .incbin "baserom.gba", 0xFC4440, 0xEC
    .global gEffectPaletteTable
gEffectPaletteTable:
    .incbin "baserom.gba", 0xFC452C, 0xEC
    .global gEffectFrameTable
gEffectFrameTable:
    .incbin "baserom.gba", 0xFC4618, 0x274
    .global gSpriteAnimGroupTable
gSpriteAnimGroupTable:
    .incbin "baserom.gba", 0xFC488C, 0x48

    .global gSpriteAnimRecord01
gSpriteAnimRecord01:
    .incbin "baserom.gba", 0xFC48D4, 0x10

    .global gSpriteAnimRecord02
gSpriteAnimRecord02:
    .incbin "baserom.gba", 0xFC48E4, 0x10

    .global gSpriteAnimRecord03
gSpriteAnimRecord03:
    .incbin "baserom.gba", 0xFC48F4, 0x10

    .global gSpriteAnimRecord04
gSpriteAnimRecord04:
    .incbin "baserom.gba", 0xFC4904, 0x10

    .global gSpriteAnimRecord05
gSpriteAnimRecord05:
    .incbin "baserom.gba", 0xFC4914, 0x20

    .global gSpriteAnimRecord06
gSpriteAnimRecord06:
    .incbin "baserom.gba", 0xFC4934, 0x20

    .global gSpriteAnimRecord07
gSpriteAnimRecord07:
    .incbin "baserom.gba", 0xFC4954, 0x20

    .global gSpriteAnimRecord08
gSpriteAnimRecord08:
    .incbin "baserom.gba", 0xFC4974, 0x8

    .global gSpriteAnimRecord09
gSpriteAnimRecord09:
    .incbin "baserom.gba", 0xFC497C, 0x8

    .global gSpriteAnimRecord10
gSpriteAnimRecord10:
    .incbin "baserom.gba", 0xFC4984, 0x10

    .global gSpriteAnimRecord11
gSpriteAnimRecord11:
    .incbin "baserom.gba", 0xFC4994, 0x10

    .global gSpriteAnimRecord12
gSpriteAnimRecord12:
    .incbin "baserom.gba", 0xFC49A4, 0x8

    .global gSpriteAnimRecord13
gSpriteAnimRecord13:
    .incbin "baserom.gba", 0xFC49AC, 0x8

    .global gSpriteAnimRecord14
gSpriteAnimRecord14:
    .incbin "baserom.gba", 0xFC49B4, 0x8

    .global gSpriteAnimRecord15
gSpriteAnimRecord15:
    .incbin "baserom.gba", 0xFC49BC, 0x8

    .global gSpriteAnimRecord16
gSpriteAnimRecord16:
    .incbin "baserom.gba", 0xFC49C4, 0x8

    .global gSpriteAnimRecord17
gSpriteAnimRecord17:
    .incbin "baserom.gba", 0xFC49CC, 0x8

    .global gSpriteAnimRecord18
gSpriteAnimRecord18:
    .incbin "baserom.gba", 0xFC49D4, 0x8

    .global gSpriteAnimRecord19
gSpriteAnimRecord19:
    .incbin "baserom.gba", 0xFC49DC, 0x8

    .global gSpriteAnimRecord20
gSpriteAnimRecord20:
    .incbin "baserom.gba", 0xFC49E4, 0x8

    .global gSpriteAnimRecord21
gSpriteAnimRecord21:
    .incbin "baserom.gba", 0xFC49EC, 0x8

    .global gSpriteAnimRecord22
gSpriteAnimRecord22:
    .incbin "baserom.gba", 0xFC49F4, 0x8

    .global gSpriteAnimRecord23
gSpriteAnimRecord23:
    .incbin "baserom.gba", 0xFC49FC, 0x8

    .global gSpriteAnimRecord24
gSpriteAnimRecord24:
    .incbin "baserom.gba", 0xFC4A04, 0x8

    .global gSpriteAnimRecord25
gSpriteAnimRecord25:
    .incbin "baserom.gba", 0xFC4A0C, 0x8

    .global gSpriteAnimRecord26
gSpriteAnimRecord26:
    .incbin "baserom.gba", 0xFC4A14, 0x8

    .global gSpriteAnimRecord27
gSpriteAnimRecord27:
    .incbin "baserom.gba", 0xFC4A1C, 0x8

    .global gSpriteAnimRecord28
gSpriteAnimRecord28:
    .incbin "baserom.gba", 0xFC4A24, 0x8

    .global gSpriteAnimRecord29
gSpriteAnimRecord29:
    .incbin "baserom.gba", 0xFC4A2C, 0x8

    .global gSpriteAnimRecord30
gSpriteAnimRecord30:
    .incbin "baserom.gba", 0xFC4A34, 0x8

    .global gSpriteAnimRecord31
gSpriteAnimRecord31:
    .incbin "baserom.gba", 0xFC4A3C, 0x8

    .global gSpriteAnimRecord32
gSpriteAnimRecord32:
    .incbin "baserom.gba", 0xFC4A44, 0x8

    .global gSpriteAnimRecord33
gSpriteAnimRecord33:
    .incbin "baserom.gba", 0xFC4A4C, 0x8

    .global gSpriteAnimRecord34
gSpriteAnimRecord34:
    .incbin "baserom.gba", 0xFC4A54, 0x8

    .global gSpriteAnimRecord35
gSpriteAnimRecord35:
    .incbin "baserom.gba", 0xFC4A5C, 0x8

    .global gSpriteAnimRecord36
gSpriteAnimRecord36:
    .incbin "baserom.gba", 0xFC4A64, 0x8

    .global gSpriteAnimRecord37
gSpriteAnimRecord37:
    .incbin "baserom.gba", 0xFC4A6C, 0x8

    .global gSpriteAnimRecord38
gSpriteAnimRecord38:
    .incbin "baserom.gba", 0xFC4A74, 0x8

    .global gSpriteAnimRecord39
gSpriteAnimRecord39:
    .incbin "baserom.gba", 0xFC4A7C, 0x10

    .global gSpriteAnimEntryTable
gSpriteAnimEntryTable:
    .4byte gSpriteAnimFrame01
    .4byte gSpriteAnimFrame02
    .4byte gSpriteAnimFrame03
    .4byte gSpriteAnimFrame04
    .4byte gSpriteAnimFrame05
    .4byte gSpriteAnimFrame06
    .4byte gSpriteAnimFrame07
    .4byte gSpriteAnimFrame08
    .4byte gSpriteAnimFrame09
    .4byte gSpriteAnimFrame10
    .4byte gSpriteAnimFrame11
    .4byte gSpriteAnimFrame12
    .4byte gSpriteAnimFrame13
    .4byte gSpriteAnimFrame14
    .4byte gSpriteAnimFrame15
    .4byte gSpriteAnimFrame16
    .4byte gSpriteAnimFrame17
    .4byte gSpriteAnimFrame18
    .4byte gSpriteAnimFrame19
    .4byte gSpriteAnimFrame20
    .4byte gSpriteAnimFrame21
    .4byte gSpriteAnimFrame22
    .4byte gSpriteAnimFrame23
    .4byte gSpriteAnimFrame24
    .incbin "baserom.gba", 0xFC4AEC
