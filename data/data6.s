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
    .incbin "baserom.gba", 0xE17F70, 0x1304
    .global gMapData
gMapData:
    .incbin "baserom.gba", 0xE19274, 0xEADCC
    .global gNullScript
gNullScript:
    .incbin "baserom.gba", 0xF04040, 0x177CC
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
