// X(ID, name(ascii), cost, types, p, t, kw, freerun, base value)
#define CARDS \
X(NONE,"-","",0,0,0,0,"",0) \
X(EZIO,"Ezio Auditore da Firenze","1B",CR|LEG|ASN,3,2,MEN,"",9.5) \
X(VETERAN,"Hookblade Veteran","U",CR|ASN,1,2,0,"",4.5) \
X(BASIM,"Basim Ibn Ishaq","UB",CR|LEG|ASN,2,2,0,"",6.5) \
X(DESMOND,"Desmond Miles","1B",CR|LEG|ASN,1,3,MEN,"",4.5) \
X(SPY,"Brotherhood Spy","1U",CR|ASN,1,3,0,"",4.5) \
X(EVIE,"Evie Frye","1U",CR|LEG|ASN,2,1,0,"",4.5) \
X(ARBAAZ,"Arbaaz Mir","RW",CR|LEG|ASN,2,2,0,"",5.5) \
X(JACOB,"Jacob Frye","2B",CR|LEG|ASN,3,2,0,"",6) \
X(SLASHER,"Unstoppable Slasher","2B",CR|ASN,2,3,DT,"",7) \
X(RATON,"Ratonhnhake:ton","WUB",CR|LEG|ASN,3,3,0,"",6.5) \
X(ROYAL,"Royal Assassin","1BB",CR|ASN,1,1,0,"",5) \
X(SHAO,"Shao Jun","1UR",CR|LEG|ASN,3,3,0,"",6) \
X(ALTAIR,"Altair Ibn-La'Ahad","RWB",CR|LEG|ASN,3,3,FS,"",5.5) \
X(ETRATAF,"Etrata, Deadly Fugitive","1UB",CR|LEG|ASN,1,4,DT,"",6) \
X(RAMSES,"Ramses, Assassin Lord","2UB",CR|LEG|ASN,4,4,DT,"",9) \
X(ARNO,"Arno Dorian","2BR",CR|LEG|ASN,3,3,DT,"",6.5) \
X(QUEEN,"Queen Marchesa","1RWB",CR|LEG|ASN,3,3,DT|HASTE,"",7.5) \
X(ETRATAS,"Etrata, the Silencer","2UB",CR|LEG|ASN,3,5,UNB,"",6.5) \
X(AYA,"Aya of Alexandria","2RW",CR|LEG|ASN,4,3,MEN|LL,"",6.5) \
X(LAYLA,"Layla Hassan","3W",CR|LEG|ASN,3,4,FS,"",5) \
X(RAVENLOFT,"Ravenloft Adventurer","3B",CR|ASN,3,4,0,"",6.5) \
X(HAYTHAM,"Haytham Kenway","2WU",CR|LEG,3,3,0,"",4.5) \
X(HAKODA,"Hakoda, Selfless Commander","3W",CR|LEG,3,5,VIG,"",4.5) \
X(THOPTERYX,"Gold-Forged Thopteryx","WU",CR|ART,1,3,FLY|LL,"",4.5) \
X(BLADEV,"Ezio, Blade of Vengeance","3UB",CR|LEG|ASN,5,5,DT,"",8.5) \
X(BAYEK,"Bayek of Siwa","3RW",CR|LEG|ASN,3,4,DS,"",7) \
X(SPHINX,"Magister Sphinx","4WUB",CR|ART,5,5,FLY,"",6) \
X(COVER,"Cover of Darkness","1B",ENC,0,0,0,"",5) \
X(GLIDER,"Mechanical Glider","1",ART|EQP,0,0,0,"",3.5) \
X(GAUNTLET,"Assassin Gauntlet","2U",ART|EQP,0,0,0,"",4) \
X(SIEGE,"Frostcliff Siege","1UR",ENC,0,0,0,"",6) \
X(ASCENSION,"Waterbender Ascension","1U",ENC,0,0,0,"",4) \
X(THEATER,"Theater of Horrors","1BR",ENC,0,0,0,"",6) \
X(BMC,"Black Market Connections","2B",ENC,0,0,0,"",8.5) \
X(PIRACY,"Coastal Piracy","2UU",ENC,0,0,0,"",6.5) \
X(EAGLE,"Eagle Vision","4U",SOR,0,0,0,"1U",0) \
X(PROPAGANDA,"Propaganda","2U",ENC,0,0,0,"",4) \
X(PRISON,"Ghostly Prison","2W",ENC,0,0,0,"",4) \
X(ENTOMB,"Entomb","B",INS,0,0,0,"",0) \
X(TUTOR,"Diabolic Tutor","2BB",SOR,0,0,0,"",0) \
X(RESTART,"Restart Sequence","3B",SOR,0,0,0,"1B",0) \
X(REVEL,"The Revelations of Ezio","2B",ENC|SAG,0,0,0,"",4) \
X(OVERPOWER,"Overpowering Attack","3RR",SOR,0,0,0,"2R",0) \
X(BOOTS,"Swiftfoot Boots","2",ART|EQP,0,0,0,"",4) \
X(CLOAK,"Haunted Cloak","3",ART|EQP,0,0,0,"",3) \
X(FOOTBLADE,"Hidden Footblade","R",ART|EQP,0,0,0,"",2.5) \
X(HAYSTACK,"Haystack","1W",ART,0,0,0,"",2.5) \
X(AVATAR,"Enter the Avatar State","W",INS,0,0,0,"",0) \
X(GETOUT,"Get Out","UU",INS,0,0,0,"",0) \
X(LEAK,"Mana Leak","1U",INS,0,0,0,"",0) \
X(MISCHIEF,"Imp's Mischief","1B",INS,0,0,0,"",0) \
X(SWAT,"Deflecting Swat","2R",INS,0,0,0,"",0) \
X(SWAN,"Swan Song","U",INS,0,0,0,"",0) \
X(SWORDS,"Swords to Plowshares","W",INS,0,0,0,"",0) \
X(PATHX,"Path to Exile","W",INS,0,0,0,"",0) \
X(GFT,"Go for the Throat","1B",INS,0,0,0,"",0) \
X(GRASP,"Infernal Grasp","1B",INS,0,0,0,"",0) \
X(TERMINATE,"Terminate","BR",INS,0,0,0,"",0) \
X(TROPHY,"Assassin's Trophy","BG",INS,0,0,0,"",0) \
X(MORTIFY,"Mortify","1WB",INS,0,0,0,"",0) \
X(UTTER,"Utter End","2WB",INS,0,0,0,"",0) \
X(KCMD,"Kolaghan's Command","1BR",INS,0,0,0,"",0) \
X(BLACKSUN,"Day of Black Sun","XBB",SOR,0,0,0,"",0) \
X(VAPORS,"Mephitic Vapors","2B",SOR,0,0,0,"",0) \
X(RALLY,"Rally the Peasants","2W",INS,0,0,0,"",0) \
X(VIEWPOINT,"Viewpoint Synchronization","4G",SOR,0,0,0,"2G",0) \
X(SOL,"Sol Ring","1",ART|ROCK,0,0,0,"",0) \
X(ARCANE,"Arcane Signet","2",ART|ROCK,0,0,0,"",0) \
X(FELLWAR,"Fellwar Stone","2",ART|ROCK,0,0,0,"",0) \
X(LANTERN,"Chromatic Lantern","3",ART|ROCK,0,0,0,"",0) \
X(WATERSKIN,"Bender's Waterskin","3",ART|ROCK,0,0,0,"",0) \
X(RELIC,"Relic of Legends","3",ART|ROCK,0,0,0,"",0) \
X(SPHERE,"Commander's Sphere","3",ART|ROCK,0,0,0,"",0) \
X(SIG_BG,"Golgari Signet","2",ART|ROCK,0,0,0,"",0) \
X(SIG_BR,"Rakdos Signet","2",ART|ROCK,0,0,0,"",0) \
X(SIG_WB,"Orzhov Signet","2",ART|ROCK,0,0,0,"",0) \
X(TALISMAN,"Talisman of Progress","2",ART|ROCK,0,0,0,"",0) \
X(T_ASSN,"token assassin menace","",CR|ASN|TKN,1,1,MEN,"",1.8) \
X(T_ASSDT,"token assassin deathtouch","",CR|ASN|TKN,1,1,DT|HASTE,"",2) \
X(T_MERC,"token shapeshifter","",CR|ASN|TKN,3,2,0,"",3.2) \
X(T_CLOAK,"token cloaked","",CR|TKN,2,2,0,"",2.6) \
X(ADEWALE,"Adewale, Breaker of Chains","1UB",CR|LEG|ASN,4,1,0,"",4.5) \
X(LYDIA,"Lydia Frye","2H",CR|LEG|ASN,3,2,SKK,"",5) \
X(WSOLDIER,"Winter Soldier, Icy Assassin","WB",CR|LEG|ASN,2,2,VIG|MEN,"",5) \
X(ROSHAN,"Roshan, Hidden Magister","3B",CR|LEG|ASN,4,4,0,"",5.5) \
X(THORN,"Thorn of the Black Rose","3B",CR|ASN,1,3,DT,"",4) \
X(NEKRA,"Nekrataal","2BB",CR|ASN,2,1,FS,"",3.8) \
X(HARLEQ,"Merciless Harlequin","2B",CR|ASN,2,1,0,"1B",3.8) \
X(LINV,"Loyal Inventor","2U",CR,2,3,VIG,"",3.2) \
X(DUALC,"Dualcaster Mage","1RR",CR,2,2,0,"",2.3) \
X(VENSER,"Venser, Shaper Savant","2UU",CR|LEG,2,2,0,"",3) \
X(CULT,"Deathcap Cultivator","1G",CR,2,1,0,"",3) \
X(LION,"Lion Vulture","3B",CR,2,2,FLY,"",6.5) \
X(DEADEYE,"Deadeye Navigator","4UU",CR,5,5,0,"",6.5) \
X(WINGS,"Cobbled Wings","2",ART|EQP,0,0,0,"",3.3) \
X(HBLADE,"Hookblade","1W",ART|EQP,0,0,0,"",3.5) \
X(TOME,"Tome of Legends","2",ART,0,0,0,"",4) \
X(ENGINE,"Lithoform Engine","4",ART|LEG,0,0,0,"",4.5) \
X(STRION,"Strionic Resonator","2",ART,0,0,0,"",4) \
X(BAUBLE,"Mishra's Bauble","0",ART,0,0,0,"",0) \
X(ALARM,"Intruder Alarm","2U",ENC,0,0,0,"",2.5) \
X(KAYA,"Kaya, Ghost Assassin","2WB",LEG|PW,0,0,0,"",5) \
X(BTRI,"Bitter Triumph","1B",INS,0,0,0,"",0) \
X(MURDER,"Murder","1BB",INS,0,0,0,"",0) \
X(PUSH,"Fatal Push","B",INS,0,0,0,"",0) \
X(FABS,"Fateful Absence","1W",INS,0,0,0,"",0) \
X(STROKE,"Stroke of Midnight","2W",INS,0,0,0,"",0) \
X(WARP,"Chaos Warp","2R",INS,0,0,0,"",0) \
X(FEED,"Feed the Swarm","1B",SOR,0,0,0,"",0) \
X(BRAINST,"Brainstorm","U",INS,0,0,0,"",0) \
X(LOOTING,"Faithless Looting","R",SOR,0,0,0,"",0) \
X(TEACH,"Mystical Teachings","3U",INS,0,0,0,"",0) \
X(RHAND,"Reckless Handling","1R",SOR,0,0,0,"",0) \
X(RAMPANT,"Rampant Growth","1G",SOR,0,0,0,"",0) \
X(SEISMIC,"Seismic Sense","G",SOR,0,0,0,"",0) \
X(STARFALL,"Starfall Invocation","3WW",SOR,0,0,0,"",0) \
X(EMBER,"Ember Island Production","3UU",SOR,0,0,0,"",0) \
X(RETFAV,"Return the Favor","1RR",INS,0,0,0,"",0) \
X(CHALICE,"Everflowing Chalice","0",ART|ROCK,0,0,0,"",0) \
X(LOCKET,"Dimir Locket","3",ART|ROCK,0,0,0,"",0) \
X(SIG_UB,"Dimir Signet","2",ART|ROCK,0,0,0,"",0) \
X(SIG_UR,"Izzet Signet","2",ART|ROCK,0,0,0,"",0) \
X(SIG_GW,"Selesnya Signet","2",ART|ROCK,0,0,0,"",0) \
X(TAL_RW,"Talisman of Conviction","2",ART|ROCK,0,0,0,"",0) \
X(TAL_RG,"Talisman of Impulse","2",ART|ROCK,0,0,0,"",0) \
X(MINDST,"Mind Stone","2",ART|ROCK,0,0,0,"",0) \
X(SOLARA,"Solar Array","3",ART|ROCK,0,0,0,"",0) \
X(LTILE,"White Lotus Tile","4",ART|ROCK,0,0,0,"",0) \
X(SKULL,"Crystal Skull, Isu Spyglass","2UU",ART|LEG|ROCK,0,0,0,"",0) \
X(PRISM,"Pentad Prism","2",ART|ROCK,0,0,0,"",0) \
X(BARRELS,"Barrels of Blasting Jelly","1",ART|ROCK,0,0,0,"",0) \
X(CKEY,"Cloud Key","3",ART,0,0,0,"",0) \
X(CRAWLER,"Crystalline Crawler","4",CR|ART,1,1,0,"",3) \
X(WBAUBLE,"Wayfarer's Bauble","1",ART,0,0,0,"",0) \
X(HSTONE,"Horizon Stone","5",ART,0,0,0,"",0) \
X(ABGROW,"Abundant Growth","G",ENC,0,0,0,"",0) \
X(SHROOTS,"Shared Roots","1G",SOR,0,0,0,"",0) \
X(EXPLORE,"Explore","1G",SOR,0,0,0,"",0) \
X(STELDER,"Sakura-Tribe Elder","1G",CR,1,1,0,"",2) \
X(HARROW,"Harrow","2G",INS,0,0,0,"",0) \
X(BIGSCORE,"Big Score","3R",INS,0,0,0,"",0) \
X(COBRA,"Lotus Cobra","1G",CR,2,1,0,"",4) \
X(GUIDE,"Great Divide Guide","1G",CR,2,3,0,"",4) \
X(TORTOISE,"Blossoming Tortoise","2GG",CR,3,3,0,"",5) \
X(EARTHK,"The Earth King","3G",CR|LEG,2,2,0,"",6) \
X(T_BEAR,"token bear","",CR|TKN,4,4,0,"",4) \
X(WRENN,"Wrenn and Realmbreaker","1GG",LEG|PW,0,0,0,"",4) \
X(CROPROT,"Crop Rotation","G",INS,0,0,0,"",0) \
X(ENERGYB,"Energybending","2",INS,0,0,0,"",0) \
X(SOLEMN,"Solemn Simulacrum","4",CR|ART,2,2,0,"",3) \
X(HART,"Burnished Hart","3",CR|ART,2,2,0,"",2.5) \
X(WLESSON,"Waterbending Lesson","3U",SOR,0,0,0,"",0) \
X(FOF,"Fact or Fiction","3U",INS,0,0,0,"",0) \
X(REUNION,"Cathartic Reunion","1R",SOR,0,0,0,"",0) \
X(NOTION,"Notion Rain","1UB",SOR,0,0,0,"",0) \
X(OPT,"Opt","U",INS,0,0,0,"",0) \
X(CONSIDER,"Consider","U",INS,0,0,0,"",0) \
X(PONDER,"Ponder","U",SOR,0,0,0,"",0) \
X(ADRESTIA,"Adrestia","3",ART|LEG|VEH,4,3,ISLW,"",4.5) \
X(JHOIRA,"Jhoira, Weatherlight Captain","2UR",CR|LEG,3,3,0,"",8) \
X(SOKKA,"Sokka, Lateral Strategist","1ZZ",CR|LEG,2,4,VIG,"",5) \
X(SOKRATES,"Sokrates, Athenian Teacher","1WU",CR|LEG,0,4,0,"",3) \
X(SLANTERN,"Soul-Guide Lantern","1",ART,0,0,0,"",0) \
X(LARCENY,"Petty Larceny","3B",SOR,0,0,0,"1B",0) \
X(X_OCR,"(their creature)","3",CR,3,3,0,"",3.5) \
X(X_OSP,"(their spell)","3",SOR,0,0,0,"",0) \
X(X_OLAND,"(their land)","",LAND,0,0,0,"",0) \
X(NARSET,"Narset, Parter of Veils","1UU",LEG|PW,0,0,0,"",4) \
X(FALLCIV,"Fall of the First Civilization","2W",ENC|SAG,0,0,0,"",3) \
X(KINDLY,"Kindly Customer","1W",CR,1,1,0,"",1.5) \
X(OVERSEER,"Inspiring Overseer","2W",CR,2,1,FLY,"",3) \
X(SHRED,"Shred Memory","1BB",SOR,0,0,0,"",0) \
X(CHORD,"Chord of Calling","GGG",INS,0,0,0,"",0) \
X(AAMBUSH,"Auditore Ambush","2UB",SOR,0,0,0,"",0) \
X(TROPHYM,"Trophy Mage","2U",CR,2,2,0,"",2.5) \
X(ANIMUS,"The Animus","2",ART|LEG,0,0,0,"",3) \
X(BEASTW,"Beast Within","2G",INS,0,0,0,"",0) \
X(HACT,"Heartless Act","1B",INS,0,0,0,"",0) \
X(DOWNFALL,"Hero's Downfall","1BB",INS,0,0,0,"",0) \
X(UPRICE,"Ultimate Price","1B",INS,0,0,0,"",0) \
X(EXORCISE,"Exorcise","1W",SOR,0,0,0,"",0) \
X(EPICD,"Epic Downfall","1B",SOR,0,0,0,"",0) \
X(DERISION,"Deadly Derision","2BB",INS,0,0,0,"",0) \
X(MCUT,"Murderous Cut","4B",INS,0,0,0,"",0) \
X(OREMORSE,"Overwhelming Remorse","4B",INS,0,0,0,"",0) \
X(ABRADE,"Abrade","1R",INS,0,0,0,"",0) \
X(LAXE,"Lightning Axe","R",INS,0,0,0,"",0) \
X(ICEBERG,"Aang's Iceberg","2W",ENC,0,0,0,"",2) \
X(SCREEN,"Trapped in the Screen","2W",ENC,0,0,0,"",2) \
X(HARDL,"Hardlight Containment","W",ENC,0,0,0,"",2) \
X(HONEST,"Honest Work","U",ENC,0,0,0,"",2) \
X(PATHRED,"Path to Redemption","1W",ENC,0,0,0,"",2) \
X(IMPRISON,"Imprisoned in the Moon","2U",ENC,0,0,0,"",2) \
X(JAILER,"Earth Kingdom Jailer","2W",CR,3,3,0,"",3) \
X(PHANTOM,"Phantom Blade","4B",ART|EQP,0,0,0,"",3.5) \
X(BOW,"Hunter's Bow","1G",ART|EQP,0,0,0,"",2.5) \
X(COLLRES,"Collective Resistance","1G",INS,0,0,0,"",0) \
X(ORIGINMB,"Origin of Metalbending","1G",INS,0,0,0,"",0) \
X(RETNAT,"Return to Nature","1G",INS,0,0,0,"",0) \
X(MITE,"Haywire Mite","1",CR|ART,1,1,0,"",1.8) \
X(VANDAL,"Masked Vandal","1G",CR|ASN,1,3,0,"",2.8) \
X(COMET,"Comet Storm","RR",INS,0,0,0,"",0) \
X(INSCR,"Inscription of Abundance","1G",INS,0,0,0,"",0) \
X(HVIGOR,"Horrid Vigor","1G",INS,0,0,0,"",0) \
X(AGALE,"Aether Gale","3UU",SOR,0,0,0,"",0) \
X(BLASPH,"Blasphemous Act","8R",SOR,0,0,0,"",0) \
X(FUMIGATE,"Fumigate","3WW",SOR,0,0,0,"",0) \
X(SOOT,"Ritual of Soot","2BB",SOR,0,0,0,"",0) \
X(WMBD,"What Must Be Done","3WW",SOR,0,0,0,"",0) \
X(AIRREV,"Airbender's Reversal","1W",INS,0,0,0,"",0) \
X(ANGINT,"Angelic Intervention","1W",INS,0,0,0,"",0) \
X(MSTAND,"Make a Stand","2W",INS,0,0,0,"",0) \
X(OCTOPUS,"Octopus Form","U",INS,0,0,0,"",0) \
X(REDLIGHT,"Redirect Lightning","2R",INS,0,0,0,"",0) \
X(REDIRECT,"Redirect","UU",INS,0,0,0,"",0) \
X(PIERCE,"Spell Pierce","U",INS,0,0,0,"",0) \
X(NEGATE,"Negate","1U",INS,0,0,0,"",0) \
X(QUENCH,"It'll Quench Ya!","1U",INS,0,0,0,"",0) \
X(NREV,"Narset's Reversal","UU",INS,0,0,0,"",0) \
X(ESCDET,"Escape Detection","1UU",INS,0,0,0,"",0) \
X(MALICE,"Undying Malice","B",INS,0,0,0,"",0) \
X(COFFIN,"The Stasis Coffin","3",ART|LEG,0,0,0,"",2.5) \
X(HELM,"Champion's Helm","3",ART|EQP,0,0,0,"",4.5) \
X(APPA,"Appa, Steadfast Guardian","2WW",CR|LEG,3,4,FLY,"",5) \
X(APPAC,"Appa, Aang's Companion","3W",CR|LEG,2,4,FLY,"",4.5) \
X(AANGN,"Aang, Air Nomad","3WW",CR|LEG,5,4,FLY|VIG,"",6) \
X(ENIGMA,"Enter the Enigma","U",SOR,0,0,0,"",0) \
X(EXPEDITE,"Expedite","R",INS,0,0,0,"",0) \
X(DISCIPLE,"Deserter's Disciple","1R",CR,2,2,0,"",3) \
X(GSTAFF,"Glider Staff","2W",ART|EQP,0,0,0,"",3.5) \
X(KITESAIL,"Kitesail","2",ART|EQP,0,0,0,"",3.3) \
X(KATANA,"Quick-Draw Katana","2",ART|EQP,0,0,0,"",3) \
X(WARAXE,"Raven Clan War-Axe","1RW",ART|EQP,0,0,0,"",3) \
X(GMASK,"Mask of Griselbrand","1BB",ART|LEG|EQP,0,0,0,"",4.5) \
X(HEADSP,"Headsplitter","1R",ART|EQP,0,0,0,"",3) \
X(HIDBL,"Hidden Blade","2",ART|EQP,0,0,0,"",3) \
X(CADUC,"Caduceus, Staff of Hermes","2W",ART|LEG|EQP,0,0,0,"",4) \
X(HELMH,"Helm of the Host","4",ART|LEG|EQP,0,0,0,"",6) \
X(TURNAB,"Turnabout","2UU",INS,0,0,0,"",0) \
X(BLEED,"Bleeding Effect","2WB",ENC,0,0,0,"",5) \
X(UPRISING,"Garruk's Uprising","2G",ENC,0,0,0,"",4) \
X(BYPASS,"Rooftop Bypass","1UB",ENC,0,0,0,"",5) \
X(OTHO,"Origin of the Hidden Ones","3R",ENC|SAG,0,0,0,"",4) \
X(GOBB,"Goblin Bombardment","1R",ENC,0,0,0,"",3) \
X(ANNIE,"Annie Joins Up","1RGW",ENC|LEG,0,0,0,"",5) \
X(SCALES,"Hardened Scales","G",ENC,0,0,0,"",2) \
X(CONQUEST,"Fire Nation's Conquest","2R",ENC,0,0,0,"",4) \
X(TUTEL,"Seismic Tutelage","3G",ENC|EQP,0,0,0,"",3.5) \
X(UFURY,"Unleash Fury","1R",INS,0,0,0,"",0) \
X(DGUARDS,"Distract the Guards","1WW",SOR,0,0,0,"1W",0) \
X(T_ROGUE,"token rogue","",CR|TKN,1,1,0,"",1.1) \
X(EMBFURY,"Embodiment of Fury","3R",CR,4,3,TRM,"",5) \
X(EMBINS,"Embodiment of Insight","4G",CR,4,4,VIG,"",5) \
X(T_ELEM,"token land elemental","",CR|TKN,3,3,HASTE,"",0.1) \
X(ALIBOU,"Alibou, Ancient Witness","3RW",CR|ART|LEG,4,5,0,"",6) \
X(IROH,"Iroh, Firebending Instructor","2R",CR|LEG,2,2,0,"",4.5) \
X(MUSIC,"Wandering Musicians","3Y",CR,2,5,0,"",4) \
X(SKYKN,"Skyknight Legionnaire","1RW",CR,2,2,FLY|HASTE,"",3.5) \
X(TYLEE,"Ty Lee, Artful Acrobat","2R",CR|LEG,3,2,0,"",4) \
X(AGATE,"Agate-Blade Assassin","1B",CR|ASN,1,3,0,"",4) \
X(AINIT,"Assassin Initiate","B",CR|ASN,1,1,0,"",3.5) \
X(AVELINE,"Aveline de Grandpre","2GG",CR|LEG|ASN,3,3,DT,"",5.5) \
X(STAB,"Aven Heartstabber","UB",CR|ASN,1,1,FLY,"",4.5) \
X(PATRI,"Brotherhood Patriarch","3B",CR|ASN,4,1,0,"",4) \
X(COMBMAN,"Combustion Man","3RR",CR|LEG|ASN,4,6,0,"",6.5) \
X(EIVOR,"Eivor, Wolf-Kissed","3RGW",CR|LEG|ASN,7,6,TRM|HASTE,"",9) \
X(HULL,"Hullcarver","B",CR|ART|ASN,1,1,DT,"",3.2) \
X(MENTOR,"Poison-Blade Mentor","1B",CR|ASN,2,1,DT,"",4) \
X(NSHADE,"Nightshade Assassin","2BB",CR|ASN,2,1,FS,"",3.8) \
X(ROOFA,"Rooftop Assassin","3B",CR|ASN,2,2,FLY|LL,"",5) \
X(SILUM,"Silumgar Assassin","1B",CR|ASN,2,1,PBIG,"",4.2) \
X(AMBUSHERS,"Brotherhood Ambushers","4B",CR|ASN,6,3,0,"3B",5) \
X(HIREDB,"Hired Blade","2B",CR|ASN,3,2,0,"",3.7) \
X(DARKB,"Darkblade Agent","1UB",CR|ASN,2,3,0,"",4.2) \
X(SHAYC,"Shay Cormac","WB",CR|LEG,1,1,0,"",2.5) \
X(SENU,"Senu, Keen-Eyed Protector","1W",CR|LEG,2,1,FLY|VIG,"",4) \
X(DRANN,"Drannith Magistrate","1W",CR,1,3,0,"",4.5) \
X(EZIOBN,"Ezio, Brash Novice","1Y",CR|LEG,1,1,0,"",3.5) \
X(GEARH,"Torrential Gearhulk","4UU",CR|ART,5,6,0,"",6.5) \
X(GODO,"Godo, Bandit Warlord","5R",CR|LEG,3,3,0,"",6) \
X(MORAUG,"Moraug, Fury of Akoum","4RR",CR|LEG,6,6,0,"",8) \
X(MSLAVER,"Mindslaver","6",ART|LEG,0,0,0,"",5) \
X(METAM,"Phyrexian Metamorph","4",CR|ART,0,0,0,"",5) \
X(CLEO,"Cleopatra, Exiled Pharaoh","2BG",CR|LEG,2,4,0,"",4.5) \
X(ZUKOC,"Zuko, Conflicted","BR",CR|LEG,2,3,0,"",2.5) \
X(T_FDN,"(face-down card)","",CR|TKN,2,2,WARD,"",3) \
X(T_ALLY,"token ally","",CR|TKN,1,1,0,"",1.1) \
X(ORVAR,"Orvar, the All-Form","3U",CR|LEG|ASN,3,3,0,"",4.5) \
X(SNAP,"Snap","1U",INS,0,0,0,"",0) \
X(FRANTIC,"Frantic Search","2U",INS,0,0,0,"",0) \
X(DIVIN,"Divination","2U",SOR,0,0,0,"",0) \
X(THIRST,"Thirst for Knowledge","2U",INS,0,0,0,"",0) \
X(GAMBIT,"Tezzeret's Gambit","3U",SOR,0,0,0,"",0) \
X(SOLVE,"Solve the Equation","2U",SOR,0,0,0,"",0) \
X(WRESOLVE,"Wrenn's Resolve","1R",SOR,0,0,0,"",0) \
X(WWHIP,"Water Whip","UU",SOR,0,0,0,"",0) \
X(LAVAC,"Lava Coil","1R",SOR,0,0,0,"",0) \
X(JSTRIKE,"Justice Strike","RW",INS,0,0,0,"",0) \
X(SOLDO,"Sold Out","3B",INS,0,0,0,"",0) \
X(NHUNGER,"Nocturnal Hunger","2B",INS,0,0,0,"",0) \
X(BANE,"Banefire","R",SOR,0,0,0,"",0) \
X(MASSACRE,"Mutinous Massacre","3BBRR",SOR,0,0,0,"",0) \
X(VRUMORS,"Vicious Rumors","B",SOR,0,0,0,"",0) \
X(RISE,"Rise of the Dread Marn","2B",INS,0,0,0,"",0) \
X(DOWNP,"Amphibian Downpour","2U",ENC,0,0,0,"",2) \
X(UNSCREAM,"Unable to Scream","U",ENC,0,0,0,"",2) \
X(WGRASP,"Watery Grasp","U",ENC,0,0,0,"",2) \
X(HEML,"Hemlock Vial","1B",ART,0,0,0,"",1.5) \
X(CRYO,"Cryogen Relic","1U",ART,0,0,0,"",2.5) \
X(BSTONE,"Brainstone","1",ART,0,0,0,"",2) \
X(KFAN,"Kyoshi Battle Fan","2",ART|EQP,0,0,0,"",2.5) \
X(LRS,"Long-Range Sensor","2R",ART,0,0,0,"",4) \
X(SUBM,"Invasion Submersible","2U",ART|VEH,0,0,0,"",3) \
X(DISINFO,"Disinformation Campaign","1UB",ENC,0,0,0,"",3) \
X(ZEPH,"Zephyr Charge","1U",ENC,0,0,0,"",3) \
X(TBOOTH,"Ticket Booth // Tunnel of Hate","2R",ENC,0,0,0,"",3) \
X(FBASC,"Firebender Ascension","1R",ENC,0,0,0,"",3) \
X(CAVE2,"The Cave of Two Lovers","3R",ENC|SAG,0,0,0,"",4) \
X(VALAK,"Valakut Exploration","2R",ENC,0,0,0,"",5) \
X(GILA,"Gilacorn","B",CR,1,1,DT,"",2) \
X(HHAWK,"Healer's Hawk","W",CR,1,1,FLY|LL,"",2.5) \
X(CFARM,"Curious Farm Animals","W",CR,1,1,0,"",1.5) \
X(BGM,"Boros Guildmage","YY",CR,2,2,0,"",2.5) \
X(HGM,"House Guildmage","UB",CR,2,2,0,"",2.8) \
X(JUNE,"June, Bounty Hunter","1B",CR|LEG,2,2,0,"",3) \
X(FIREW,"Reckless Fireweaver","1R",CR,1,3,0,"",2.5) \
X(TVIEW,"Towering Viewpoint","2",CR|ART,0,4,REA|DEFN,"",2) \
X(ADEN,"Assassin Den","3U",CR,2,4,DEFN,"",2.5) \
X(LADV,"Labyrinth Adversary","3R",CR,4,3,TRM,"",3.8) \
X(TYLEEC,"Ty Lee, Chi Blocker","2U",CR|LEG,2,1,0,"",3) \
X(HERALD,"Nebelgast Herald","2U",CR,2,1,FLY,"",3.2) \
X(SPIRK,"Foggy Swamp Spirit Keeper","1UB",CR,2,4,LL,"",4.5) \
X(VEGA,"Vega, the Watcher","1WU",CR|LEG,2,2,FLY,"",3.5) \
X(VRANGERS,"Verge Rangers","2W",CR,3,3,FS,"",3.8) \
X(CULLER,"Swarm Culler","3B",CR,2,4,FLY,"",4) \
X(RAKDM,"Rakdos, the Muscle","2BBR",CR|LEG,6,5,FLY|TRM,"",8) \
X(FLAZ,"Fire Lord Azula","1UBR",CR|LEG,4,4,0,"",5.5) \
X(OZAI,"Ozai, the Phoenix King","2BBRR",CR|LEG,7,7,TRM|HASTE,"",8.5) \
X(KAPPA,"Kappa Cannoneer","5U",CR|ART,4,4,WARD,"",6.5) \
X(HUSK,"Huskburster Swarm","7B",CR,6,6,MEN|DT,"",6.5) \
X(T_ZOMB,"token zombie berserker","",CR|TKN,2,2,0,"",1.7) \
X(T_MAN,"(manifested card)","",CR|TKN,2,2,0,"",1.7) \
X(T_SOLD,"token soldier","",CR|TKN,2,2,0,"",1.9) \
X(T_SPIR,"token spirit","",CR|TKN,1,1,UNB,"",1.6) \
X(BLANK,"(blank)","WWWWWWUUUUUU",SOR,0,0,0,"",0) \
X(FIRSTLAND,"-","",0,0,0,0,"",0) \
X(COMMAND_TOWER,"Command Tower","",LAND,0,0,0,"",0) \
X(ORCHARD,"Exotic Orchard","",LAND,0,0,0,"",0) \
X(ANCESTRY,"Path of Ancestry","",LAND,0,0,0,"",0) \
X(HQ,"Brotherhood Headquarters","",LAND,0,0,0,"",0) \
X(ABSTERGO,"Abstergo Entertainment","",LAND|LEG,0,0,0,"",0) \
X(TUNNEL,"Secret Tunnel","",LAND,0,0,0,"",0) \
X(COURTYARD,"Concealed Courtyard","",LAND,0,0,0,"",0) \
X(CHAPEL,"Isolated Chapel","",LAND,0,0,0,"",0) \
X(CATACOMB,"Drowned Catacomb","",LAND,0,0,0,"",0) \
X(HOLLOW,"Sunken Hollow","",LAND,0,0,0,"",0) \
X(DSUMMIT,"Dragonskull Summit","",LAND,0,0,0,"",0) \
X(MARSH,"Smoldering Marsh","",LAND,0,0,0,"",0) \
X(WCEMETERY,"Woodland Cemetery","",LAND,0,0,0,"",0) \
X(BFORGE,"Battlefield Forge","",LAND,0,0,0,"",0) \
X(SFALLS,"Sulfur Falls","",LAND,0,0,0,"",0) \
X(HARBOR,"Hinterland Harbor","",LAND,0,0,0,"",0) \
X(PSTREAM,"Prairie Stream","",LAND,0,0,0,"",0) \
X(GFORTRESS,"Glacial Fortress","",LAND,0,0,0,"",0) \
X(WCHASM,"Woodland Chasm","",LAND,0,0,0,"",0) \
X(JSHRINE,"Jungle Shrine","",LAND,0,0,0,"",0) \
X(RSUMMIT,"Radiant Summit","",LAND,0,0,0,"",0) \
X(ESTUARY,"Choked Estuary","",LAND,0,0,0,"",0) \
X(FRUINS,"Foreboding Ruins","",LAND,0,0,0,"",0) \
X(URIVER,"Underground River","",LAND,0,0,0,"",0) \
X(SSPRINGS,"Sulfurous Springs","",LAND,0,0,0,"",0) \
X(SRUINS,"Sunken Ruins","",LAND,0,0,0,"",0) \
X(CLIFFTOP,"Clifftop Retreat","",LAND,0,0,0,"",0) \
X(FVILLAGE,"Fortified Village","",LAND,0,0,0,"",0) \
X(FSNARL,"Frostboil Snarl","",LAND,0,0,0,"",0) \
X(GTRAIL,"Game Trail","",LAND,0,0,0,"",0) \
X(RUMBLE,"Rumble Arena","",LAND,0,0,0,"",0) \
X(HIDEOUT,"White Lotus Hideout","",LAND,0,0,0,"",0) \
X(ENCAMP,"Survivors' Encampment","",LAND,0,0,0,"",0) \
X(PLAINS,"Plains","",LAND|BASIC,0,0,0,"",0) \
X(ISLAND,"Island","",LAND|BASIC,0,0,0,"",0) \
X(SWAMP,"Swamp","",LAND|BASIC,0,0,0,"",0) \
X(MOUNTAIN,"Mountain","",LAND|BASIC,0,0,0,"",0) \
X(FOREST,"Forest","",LAND|BASIC,0,0,0,"",0) \
X(AWASTES,"Adarkar Wastes","",LAND,0,0,0,"",0) \
X(CBLUFFS,"Cascade Bluffs","",LAND,0,0,0,"",0) \
X(DWCATA,"Darkwater Catacombs","",LAND,0,0,0,"",0) \
X(EVOWILDS,"Evolving Wilds","",LAND,0,0,0,"",0) \
X(TERRAEXP,"Terramorphic Expanse","",LAND,0,0,0,"",0) \
X(VCITY,"Vibrant Cityscape","",LAND,0,0,0,"",0) \
X(FCSNARL,"Furycalm Snarl","",LAND,0,0,0,"",0) \
X(MMONAST,"Mystic Monastery","",LAND,0,0,0,"",0) \
X(RCRAG,"Rootbound Crag","",LAND,0,0,0,"",0) \
X(RPRAIRIE,"Rugged Prairie","",LAND,0,0,0,"",0) \
X(SBRIDGE,"Shadowblood Ridge","",LAND,0,0,0,"",0) \
X(SHREEF,"Shivan Reef","",LAND,0,0,0,"",0) \
X(SPIRE,"Spire of Industry","",LAND,0,0,0,"",0) \
X(SPGROVE,"Sunpetal Grove","",LAND,0,0,0,"",0) \
X(PASSAGE,"Rogue's Passage","",LAND,0,0,0,"",0) \
X(TMOOR,"Thriving Moor","",LAND,0,0,0,"",0) \
X(TDQ,"Temple of the Dragon Queen","",LAND,0,0,0,"",0) \
X(CMDBR,"Command Bridge","",LAND,0,0,0,"",0) \
X(MYCO,"The Mycosynth Gardens","",LAND,0,0,0,"",0) \
X(CSLOUGH,"Canyon Slough","",LAND,0,0,0,"",0) \
X(TDECEIT,"Temple of Deceit","",LAND,0,0,0,"",0) \
X(TMALICE,"Temple of Malice","",LAND,0,0,0,"",0) \
X(TMALADY,"Temple of Malady","",LAND,0,0,0,"",0) \
X(TSILENCE,"Temple of Silence","",LAND,0,0,0,"",0) \
X(ITUNNEL,"Ice Tunnel","",LAND,0,0,0,"",0) \
X(UCAVE,"Urza's Cave","",LAND,0,0,0,"",0) \
X(CCOURT,"Cabaretti Courtyard","",LAND,0,0,0,"",0) \
X(TISLE,"Thriving Isle","",LAND,0,0,0,"",0) \
X(TGROVE,"Thriving Grove","",LAND,0,0,0,"",0) \
X(THEATH,"Thriving Heath","",LAND,0,0,0,"",0) \
X(FBSWAMP,"Foggy Bottom Swamp","",LAND,0,0,0,"",0) \
X(MSEWER,"Murky Sewer","",LAND,0,0,0,"",0) \
X(NMANOR,"Neglected Manor","",LAND,0,0,0,"",0) \
X(REAGLE,"Raven Eagle","2B",CR|ASN,2,3,FLY,"",5) \
X(DAILI,"Dai Li Agents","3BG",CR,3,4,0,"",6) \
X(T_EARTH,"token earthbent land","",CR|TKN,0,0,HASTE,"",.4)
