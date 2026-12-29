// X(ID, short name (before " // "), cost, types, power, toughness, keywords, pilot value on the battlefield)
// cost letters: U B R, digits generic, X ignored, Y = U/R hybrid, Z = U/B hybrid
#define CARDS \
X(NONE,"-","",0,0,0,0,0) \
X(AZULA,"Fire Lord Azula","1UBR",CR|LEG,4,4,0,10) \
X(SKA,"Storm-Kiln Artist","3R",CR,2,2,0,7.5) \
X(ARCH,"Archmage Emeritus","2UU",CR,2,2,0,8) \
X(ELECTRO,"Electro, Assaulting Battery","1RR",CR|LEG,2,3,FLY,4.5) \
X(DUAL,"Dualcaster Mage","1RR",CR|FLASH,2,2,0,2.2) \
X(GEARHULK,"Torrential Gearhulk","4UU",CR|ART|FLASH,5,6,0,6) \
X(OZAI,"Ozai, the Phoenix King","2BBRR",CR|LEG,7,7,HASTE|TRM,8) \
X(GODO,"Godo, Bandit Warlord","5R",CR|LEG,3,3,0,8) \
X(FAMILIAR,"Nightscape Familiar","1B",CR,1,1,0,4) \
X(GOBELEC,"Goblin Electromancer","UR",CR,2,2,0,4) \
X(MENTOR,"Stormcatch Mentor","UR",CR,1,1,HASTE,4) \
X(THERMO,"Thermo-Alchemist","1R",CR,0,3,DEFN,3.5) \
X(VENSER,"Venser, Shaper Savant","2UU",CR|LEG|FLASH,2,2,0,2.2) \
X(MALCOLM,"Malcolm, the Eyes","UR",CR|LEG,2,2,FLY|HASTE,4) \
X(JHOIRA,"Jhoira, Weatherlight Captain","2UR",CR|LEG,3,3,0,4.5) \
X(LION,"Lion Vulture","3B",CR,2,2,FLY,5) \
X(AZHUNT,"Azula, On the Hunt","3B",CR|LEG,4,3,0,4.5) \
X(ZUKOX,"Zuko, Exiled Prince","3R",CR|LEG,4,3,0,4.5) \
X(RANSHAW,"Ran and Shaw","3RR",CR|LEG,4,4,FLY,5) \
X(CRUEL,"Cruel Administrator","3BR",CR,5,4,0,4.5) \
X(DSWARM,"Dragonfly Swarm","1UR",CR,0,3,FLY|WARD,4) \
X(HERALD,"Nebelgast Herald","2U",CR|FLASH,2,1,FLY,2.5) \
X(TYLEE,"Ty Lee, Chi Blocker","2U",CR|LEG|FLASH,2,1,0,3) \
X(EVIE,"Evie Frye","1U",CR|LEG,2,1,0,3.5) \
X(JACOB,"Jacob Frye","2B",CR|LEG,3,2,0,3) \
X(LYDIA,"Lydia Frye","2Z",CR|LEG,3,2,0,2.5) \
X(LOLI,"Lo and Li, Twin Tutors","4B",CR|LEG,2,2,0,4) \
X(LINV,"Loyal Inventor","2U",CR,2,3,VIG,3.2) \
X(HARLEQ,"Merciless Harlequin","2B",CR,2,1,0,3.4) \
X(THORN,"Thorn of the Black Rose","3B",CR,1,3,DT,4.5) \
X(ROYAL,"Royal Assassin","1BB",CR,1,1,0,4) \
X(DEADEYE,"Deadeye Navigator","4UU",CR,5,5,0,4.5) \
X(YUE,"Yue, the Moon Spirit","3U",CR|LEG,3,3,FLY|VIG,4.5) \
X(EMBFURY,"Embodiment of Fury","3R",CR,4,3,TRM,3) \
X(MORAUG,"Moraug, Fury of Akoum","4RR",CR|LEG,6,6,0,6) \
X(CRAWLER,"Crystalline Crawler","4",CR|ART,1,1,0,5) \
X(ADEWALE,"Ad\303\251wal\303\251, Breaker of Chains","1UB",CR|LEG,4,1,0,2.6) \
X(ZEI,"Professor Zei, Anthropologist","YY",CR|LEG,0,3,0,3) \
X(KNIGHT,"Xerex Strobe-Knight","2U",CR,2,2,FLY|VIG,3.5) \
X(SOLEMN,"Solemn Simulacrum","4",CR|ART,2,2,0,5) \
X(THOUGHTM,"Thought Monitor","6U",CR|ART,2,2,FLY,6.2) \
X(ZUKOAH,"Zuko, Avatar Hunter","3RR",CR|LEG,4,5,0,5) \
X(TROPHY,"Trophy Mage","2U",CR,2,2,0,3.5) \
X(METAMORPH,"Phyrexian Metamorph","3U",CR|ART,2,2,0,4) \
X(COMBMAN,"Combustion Man","3RR",CR|LEG,4,6,0,4.5) \
X(SENTINELS,"Fire Nation Sentinels","3BB",CR,4,4,0,3) \
X(FSAGES,"Fire Sages","1R",CR,2,2,0,2.6) \
X(KOH,"Koh, the Face Stealer","4BB",CR|LEG,6,6,0,6) \
X(LABADV,"Labyrinth Adversary","3R",CR,4,3,TRM,3) \
X(MVSLAYER,"Most Valuable Slayer","3R",CR,2,4,0,2.8) \
X(NPATROL,"North Pole Patrol","2U",CR,2,3,0,2.8) \
X(T_SOLDIER,"token soldier firebending","",CR|TKN,2,2,0,1.8) \
X(T_BODY,"token 2/2","",CR|TKN,2,2,0,1.4) \
X(T_MERC,"token 3/2","",CR|TKN,3,2,0,2.4) \
X(SOL,"Sol Ring","1",ART|ROCK,0,0,0,0) \
X(ARCANE,"Arcane Signet","2",ART|ROCK,0,0,0,0) \
X(LANTERN,"Chromatic Lantern","3",ART|ROCK,0,0,0,0) \
X(SIG_UB,"Dimir Signet","2",ART|ROCK,0,0,0,0) \
X(SIG_UR,"Izzet Signet","2",ART|ROCK,0,0,0,0) \
X(SIG_BR,"Rakdos Signet","2",ART|ROCK,0,0,0,0) \
X(MINDST,"Mind Stone","2",ART|ROCK,0,0,0,0) \
X(CHALICE,"Everflowing Chalice","0",ART|ROCK,0,0,0,0) \
X(WATERSKIN,"Bender's Waterskin","3",ART|ROCK,0,0,0,0) \
X(FELLWAR,"Fellwar Stone","2",ART|ROCK,0,0,0,0) \
X(SPHERE,"Commander's Sphere","3",ART|ROCK,0,0,0,0) \
X(SOLARR,"Solar Array","3",ART|ROCK,0,0,0,0) \
X(RELICL,"Relic of Legends","3",ART|ROCK,0,0,0,0) \
X(PTALIS,"Pristine Talisman","3",ART|ROCK,0,0,0,0) \
X(CRYOGEN,"Cryogen Relic","1U",ART,0,0,0,3.2) \
X(LOCKET,"Dimir Locket","3",ART|ROCK,0,0,0,0) \
X(PRISM,"Pentad Prism","2",ART|ROCK,0,0,0,0) \
X(SKULL,"Crystal Skull, Isu Spyglass","2UU",ART|LEG|ROCK,0,0,0,0) \
X(BOOTS,"Swiftfoot Boots","2",ART|EQP,0,0,0,4.5) \
X(CHELM,"Champion's Helm","3",ART|EQP,0,0,0,4) \
X(CLOAK,"Haunted Cloak","3",ART|EQP,0,0,0,3.3) \
X(FOOTB,"Hidden Footblade","R",ART|EQP|FLASH,0,0,0,2.4) \
X(GLAM,"Glamdring, Foe-hammer","2",ART|EQP|LEG,0,0,0,4.5) \
X(HELMH,"Helm of the Host","4",ART|EQP|LEG,0,0,0,4) \
X(MASK,"Mask of Griselbrand","1BB",ART|EQP|LEG,0,0,0,3.5) \
X(GLIDER,"Mechanical Glider","1",ART|EQP,0,0,0,2.4) \
X(GAUNT,"Assassin Gauntlet","2U",ART|EQP,0,0,0,3.2) \
X(TOME,"Tome of Legends","2",ART,0,0,0,4.8) \
X(HORIZON,"Horizon Stone","5",ART,0,0,0,4.5) \
X(RECORD,"Cursed Recording","2RR",ART,0,0,0,5) \
X(STRION,"Strionic Resonator","2",ART,0,0,0,4.5) \
X(LITHO,"Lithoform Engine","4",ART|LEG,0,0,0,4.5) \
X(INSIGHT,"Insight Engine","2U",ART,0,0,0,5.5) \
X(COFFIN,"The Stasis Coffin","3",ART|LEG,0,0,0,2.6) \
X(SGLANT,"Soul-Guide Lantern","1",ART,0,0,0,1.8) \
X(SYLEX,"Karn's Sylex","3",ART|LEG,0,0,0,2) \
X(SLAVER,"Mindslaver","6",ART|LEG,0,0,0,4) \
X(CLOUDKEY,"Cloud Key","3",ART,0,0,0,4) \
X(BAUBLE,"Mishra's Bauble","0",ART,0,0,0,2.5) \
X(FLASK,"Elsewhere Flask","2",ART,0,0,0,2.8) \
X(THEATER,"Theater of Horrors","1BR",ENC,0,0,0,5.5) \
X(BMC,"Black Market Connections","2B",ENC,0,0,0,8.5) \
X(PROPAGANDA,"Propaganda","2U",ENC,0,0,0,4) \
X(SIEGE,"Frostcliff Siege","1UR",ENC,0,0,0,5) \
X(COVER,"Cover of Darkness","1B",ENC,0,0,0,3) \
X(PIRACY,"Coastal Piracy","2UU",ENC,0,0,0,4) \
X(WASC,"Waterbender Ascension","1U",ENC,0,0,0,3.2) \
X(FASC,"Firebender Ascension","1R",ENC,0,0,0,3.6) \
X(BOMB,"Goblin Bombardment","1R",ENC,0,0,0,2) \
X(ALARM,"Intruder Alarm","2U",ENC,0,0,0,0) \
X(REVEZIO,"The Revelations of Ezio","2B",ENC,0,0,0,2.8) \
X(NARSET,"Narset, Parter of Veils","1UU",PW|LEG,0,0,0,5.5) \
X(ACCESS,"Cramped Vents","3B",ENC,0,0,0,3) \
X(IMPRISON,"Imprisoned in the Moon","2U",ENC|AURA,0,0,0,0) \
X(HONEST,"Honest Work","U",ENC|AURA,0,0,0,0) \
X(UNSCREAM,"Unable to Scream","U",ENC|AURA,0,0,0,0) \
X(DOWNPOUR,"Amphibian Downpour","2U",ENC|AURA|FLASH,0,0,0,0) \
X(COMET,"Comet Storm","XRR",INS,0,0,0,0) \
X(EDOM,"Electrodominance","XRR",INS,0,0,0,0) \
X(ROKUM,"Roku's Mastery","XRR",INS,0,0,0,0) \
X(BANEFIRE,"Banefire","XR",SOR,0,0,0,0) \
X(NREV,"Narset's Reversal","UU",INS,0,0,0,0) \
X(RTF,"Return the Favor","RR",INS,0,0,0,0) \
X(FSEARCH,"Frantic Search","2U",INS,0,0,0,0) \
X(TURN,"Turnabout","2UU",INS,0,0,0,0) \
X(SNAP,"Snap","1U",INS,0,0,0,0) \
X(TEACH,"Mystical Teachings","3U",INS,0,0,0,0) \
X(SHRED,"Shred Memory","1B",INS,0,0,0,0) \
X(ENTOMB,"Entomb","B",INS,0,0,0,0) \
X(BRAINST,"Brainstorm","U",INS,0,0,0,0) \
X(OPT,"Opt","U",INS,0,0,0,0) \
X(CONSIDER,"Consider","U",INS,0,0,0,0) \
X(THIRST,"Thirst for Knowledge","2U",INS,0,0,0,0) \
X(BIGSCORE,"Big Score","3R",INS,0,0,0,0) \
X(THRILL,"Thrill of Possibility","1R",INS,0,0,0,0) \
X(FOF,"Fact or Fiction","3U",INS,0,0,0,0) \
X(PULL,"Pull from Tomorrow","XUU",INS,0,0,0,0) \
X(ABANDON,"Abandon Attachments","1Y",INS|LES,0,0,0,0) \
X(EXPEDITE,"Expedite","R",INS,0,0,0,0) \
X(FISTS,"Fists of Flame","1R",INS,0,0,0,0) \
X(CRESC,"Blazing Crescendo","1R",INS,0,0,0,0) \
X(CUNNING,"Cunning Maneuver","1R",INS,0,0,0,0) \
X(ENERGY,"Energybending","2",INS|LES,0,0,0,0) \
X(NEONATE,"Neonate's Rush","2R",INS,0,0,0,0) \
X(AUGURY,"Experimental Augury","1U",INS,0,0,0,0) \
X(MIRRODIN,"Mirrodin Avenged","B",INS,0,0,0,0) \
X(COMINGHOT,"Coming In Hot","R",INS,0,0,0,0) \
X(SOLSTICE,"Solstice Revelations","2R",INS|LES,0,0,0,0) \
X(ESCDET,"Escape Detection","1UU",INS,0,0,0,0) \
X(FNATTACKS,"Fire Nation Attacks","4R",INS,0,0,0,0) \
X(AGNIKAI,"The Last Agni Kai","1R",INS,0,0,0,0) \
X(FURY,"Unleash Fury","1R",INS,0,0,0,0) \
X(AMOK,"Run Amok","1R",INS,0,0,0,0) \
X(TINSIDE,"Turn Inside Out","R",INS,0,0,0,0) \
X(MALICE,"Undying Malice","B",INS,0,0,0,0) \
X(OCTO,"Octopus Form","U",INS|LES,0,0,0,0) \
X(SWAN,"Swan Song","U",INS,0,0,0,0) \
X(NEGATE,"Negate","1U",INS,0,0,0,0) \
X(LEAK,"Mana Leak","1U",INS,0,0,0,0) \
X(QUENCH,"It'll Quench Ya!","1U",INS|LES,0,0,0,0) \
X(PIERCE,"Spell Pierce","U",INS,0,0,0,0) \
X(GETOUT,"Get Out","UU",INS,0,0,0,0) \
X(DENY,"Deny Entry","2U",INS,0,0,0,0) \
X(REDIRECT,"Redirect","UU",INS,0,0,0,0) \
X(RLIGHT,"Redirect Lightning","R",INS|LES,0,0,0,0) \
X(SWAT,"Deflecting Swat","2R",INS,0,0,0,0) \
X(MISCHIEF,"Imp's Mischief","1B",INS,0,0,0,0) \
X(TERMINATE,"Terminate","BR",INS,0,0,0,0) \
X(BTRI,"Bitter Triumph","1B",INS,0,0,0,0) \
X(HACT,"Heartless Act","1B",INS,0,0,0,0) \
X(GRASP,"Infernal Grasp","1B",INS,0,0,0,0) \
X(GFT,"Go for the Throat","1B",INS,0,0,0,0) \
X(UPRICE,"Ultimate Price","1B",INS,0,0,0,0) \
X(PUSH,"Fatal Push","B",INS,0,0,0,0) \
X(DOWNFALL,"Hero's Downfall","1BB",INS,0,0,0,0) \
X(MURDER,"Murder","1BB",INS,0,0,0,0) \
X(DERISION,"Deadly Derision","2BB",INS,0,0,0,0) \
X(MCUT,"Murderous Cut","4B",INS,0,0,0,0) \
X(SOLDOUT,"Sold Out","3B",INS,0,0,0,0) \
X(ABRADE,"Abrade","1R",INS,0,0,0,0) \
X(KCMD,"Kolaghan's Command","1BR",INS,0,0,0,0) \
X(WARP,"Chaos Warp","2R",INS,0,0,0,0) \
X(LSTRIKE,"Lightning Strike","1R",INS,0,0,0,0) \
X(LAXE,"Lightning Axe","R",INS,0,0,0,0) \
X(FBLESSON,"Firebending Lesson","R",INS|LES,0,0,0,0) \
X(MISTHIOS,"Misthios's Fury","1R",INS,0,0,0,0) \
X(VOLT,"Volt Charge","2R",INS,0,0,0,0) \
X(FORDING,"Failed Fording","1U",INS,0,0,0,0) \
X(UNEXPL,"Unexplained Disappearance","1U",INS,0,0,0,0) \
X(TAKEDOWN,"Artful Takedown","2UB",INS,0,0,0,0) \
X(ALWAYSLIES,"Azula Always Lies","1B",INS|LES,0,0,0,0) \
X(LOSTDAYS,"Lost Days","4U",INS|LES,0,0,0,0) \
X(ZEXILE,"Zuko's Exile","5",INS|LES,0,0,0,0) \
X(DECREE,"Decree of Pain","6BB",SOR,0,0,0,0) \
X(SOLVE,"Solve the Equation","2U",SOR,0,0,0,0) \
X(DTUTOR,"Diabolic Tutor","2BB",SOR,0,0,0,0) \
X(RHAND,"Reckless Handling","1R",SOR,0,0,0,0) \
X(PONDER,"Ponder","U",SOR,0,0,0,0) \
X(WLESSON,"Waterbending Lesson","3U",SOR|LES,0,0,0,0) \
X(EAGLE,"Eagle Vision","4U",SOR,0,0,0,0) \
X(REUNION,"Cathartic Reunion","1R",SOR,0,0,0,0) \
X(LOOTING,"Faithless Looting","R",SOR,0,0,0,0) \
X(WRENNR,"Wrenn's Resolve","1R",SOR,0,0,0,0) \
X(NOTION,"Notion Rain","1UB",SOR,0,0,0,0) \
X(ENIGMA,"Enter the Enigma","U",SOR,0,0,0,0) \
X(EIP,"Ember Island Production","3UU",SOR,0,0,0,0) \
X(OVERP,"Overpowering Attack","3RR",SOR,0,0,0,0) \
X(GALE,"Aether Gale","3UU",SOR,0,0,0,0) \
X(SOOT,"Ritual of Soot","2BB",SOR,0,0,0,0) \
X(BLACKSUN,"Day of Black Sun","XBB",SOR,0,0,0,0) \
X(BLASACT,"Blasphemous Act","8R",SOR,0,0,0,0) \
X(INUNDATE,"Inundate","3UUU",SOR,0,0,0,0) \
X(RAGS,"Rags","2BB",SOR,0,0,0,0) \
X(VAPORS,"Mephitic Vapors","2B",SOR,0,0,0,0) \
X(FEED,"Feed the Swarm","1B",SOR,0,0,0,0) \
X(FIRSTLAND,"-land-","",0,0,0,0,0) \
X(COMMAND_TOWER,"Command Tower","",LAND,0,0,0,0) \
X(ORCHARD,"Exotic Orchard","",LAND,0,0,0,0) \
X(SPIRE,"Spire of Industry","",LAND,0,0,0,0) \
X(SREEF,"Shivan Reef","",LAND,0,0,0,0) \
X(URIVER,"Underground River","",LAND,0,0,0,0) \
X(SSPRINGS,"Sulfurous Springs","",LAND,0,0,0,0) \
X(ESTUARY,"Choked Estuary","",LAND,0,0,0,0) \
X(FRUINS,"Foreboding Ruins","",LAND,0,0,0,0) \
X(FSNARL,"Frostboil Snarl","",LAND,0,0,0,0) \
X(CBLUFFS,"Cascade Bluffs","",LAND,0,0,0,0) \
X(SRUINS,"Sunken Ruins","",LAND,0,0,0,0) \
X(SFALLS,"Sulfur Falls","",LAND,0,0,0,0) \
X(CATACOMB,"Drowned Catacomb","",LAND,0,0,0,0) \
X(DSUMMIT,"Dragonskull Summit","",LAND,0,0,0,0) \
X(HOLLOW,"Sunken Hollow","",LAND,0,0,0,0) \
X(MARSH,"Smoldering Marsh","",LAND,0,0,0,0) \
X(ANCESTRY,"Path of Ancestry","",LAND,0,0,0,0) \
X(SLOUGH,"Canyon Slough","",LAND,0,0,0,0) \
X(DCATA,"Darkwater Catacombs","",LAND,0,0,0,0) \
X(SBRIDGE,"Shadowblood Ridge","",LAND,0,0,0,0) \
X(FNPALACE,"Fire Nation Palace","",LAND,0,0,0,0) \
X(PASSAGE,"Rogue's Passage","",LAND,0,0,0,0) \
X(WILDS,"Evolving Wilds","",LAND,0,0,0,0) \
X(EXPANSE,"Terramorphic Expanse","",LAND,0,0,0,0) \
X(CITYSCAPE,"Vibrant Cityscape","",LAND,0,0,0,0) \
X(TDECEIT,"Temple of Deceit","",LAND,0,0,0,0) \
X(TEPIPHANY,"Temple of Epiphany","",LAND,0,0,0,0) \
X(TMALICE,"Temple of Malice","",LAND,0,0,0,0) \
X(TBLUFF,"Thriving Bluff","",LAND,0,0,0,0) \
X(TISLE,"Thriving Isle","",LAND,0,0,0,0) \
X(TMOOR,"Thriving Moor","",LAND,0,0,0,0) \
X(BACKWATER,"Dismal Backwater","",LAND,0,0,0,0) \
X(AENGINE,"Airship Engine Room","",LAND,0,0,0,0) \
X(SPASS,"Serpent's Pass","",LAND,0,0,0,0) \
X(ICETUN,"Ice Tunnel","",LAND,0,0,0,0) \
X(RUMBLE,"Rumble Arena","",LAND,0,0,0,0) \
X(ABSTERGO,"Abstergo Entertainment","",LAND|LEG,0,0,0,0) \
X(SANDBAR,"Lonely Sandbar","",LAND,0,0,0,0) \
X(CBRIDGE,"Command Bridge","",LAND,0,0,0,0) \
X(HIDEOUT,"White Lotus Hideout","",LAND,0,0,0,0) \
X(ENCAMP,"Survivors' Encampment","",LAND,0,0,0,0) \
X(ISLAND,"Island","",LAND|BASIC,0,0,0,0) \
X(SWAMP,"Swamp","",LAND|BASIC,0,0,0,0) \
X(MOUNTAIN,"Mountain","",LAND|BASIC,0,0,0,0) \
X(RAVEN,"Raven Eagle","2B",CR,2,3,FLY,4) \
X(SEEDSHARK,"Chrome Host Seedshark","2U",CR,2,4,FLY,4.5) \
X(WBAUBLE,"Wayfarer's Bauble","1",ART,0,0,0,0) \
X(CHAINR,"Chain Reaction","2RR",SOR,0,0,0,0) \
X(T_ELEM,"token land 3/3","",CR|TKN,3,3,HASTE|TRM,1.0) \
X(FWEAVER,"Reckless Fireweaver","1R",CR,1,3,0,3.5) \
X(ZHAO,"Zhao, Ruthless Admiral","2WW",CR|LEG,3,4,0,4.2) \
X(GARDENS,"The Mycosynth Gardens","",LAND,0,0,0,0) \
X(BARRIERB,"Barrier of Bones","B",CR,0,3,DEFN,1.6) \
X(SPYBUG,"Dimir Spybug","UB",CR,1,1,FLY,2.4) \
X(CORETAP,"Coretapper","2",CR|ART,1,1,0,1.2) \
X(OVERSEER,"Steel Overseer","2",CR|ART,1,1,0,1.4) \
X(SKATE,"Deepglow Skate","4U",CR,3,3,0,3) \
X(SKAAB,"Halo-Charged Skaab","4U",CR,4,4,0,3.8) \
X(HBLADE,"Hired Blade","2B",CR|FLASH,3,2,0,2) \
X(DEPTHG,"Karsus Depthguard","2R",CR,4,3,DEFN,2) \
X(ORVAR,"Orvar, the All-Form","3U",CR|LEG,3,3,0,3.8) \
X(SABOT,"Sabotender","1R",CR,2,1,0,2.4) \
X(TURTLES,"Turtle-Seals","3U",CR,2,4,VIG,2.4) \
X(YARCH,"Yuyan Archers","1R",CR,3,1,0,2.2) \
X(TERROR,"The Terror of Serpent's Pass","5UU",CR|LEG,8,8,HEX,6) \
X(BSTONE,"Brainstone","1",ART,0,0,0,2.6) \
X(CSTAR,"Chromatic Star","1",ART,0,0,0,2.6) \
X(COATING,"Liquimetal Coating","2",ART,0,0,0,.4) \
X(ZURAN,"Zuran Orb","0",ART,0,0,0,.7) \
X(METEOR,"Meteor Sword","7",ART,0,0,0,0) \
X(SWTRAP,"Swampsnare Trap","2B",ENC|AURA,0,0,0,0) \
X(DRILL,"Drill Too Deep","1R",INS,0,0,0,0) \
X(SPYNET,"Spy Network","U",INS,0,0,0,0) \
X(GLIMPSE,"Glimpse the Cosmos","1U",SOR,0,0,0,0) \
X(RESTART,"Restart Sequence","3B",SOR,0,0,0,0) \
X(TRANQ,"Tranquilize","1U",SOR,0,0,0,0) \
X(UNISURV,"Universal Surveillance","XUUU",SOR,0,0,0,0) \
X(GFURN,"Great Furnace","",LAND|ART,0,0,0,0) \
X(SEATS,"Seat of the Synod","",LAND|ART,0,0,0,0) \
X(LWAX,"Lwaxana Troi, Charming Guest","1R",CR|LEG,2,2,0,5)
