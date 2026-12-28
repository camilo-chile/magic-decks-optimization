// id, name, cost (W U R, digits generic, P = blue or 2 life), types, power, toughness, keywords, base value (points: a card = 3, a mana = about 1)
#define CARDS \
X(NONE,"","",0,0,0,0,0) \
X(KILO,"Kilo, Apogee Mind","WUR",CR|ART|LEG,3,3,HASTE,9) \
/* mana */ \
X(SOLRING,"Sol Ring","1",ART|ROCK,0,0,0,4) \
X(SIGNET,"Arcane Signet","2",ART|ROCK,0,0,0,3) \
X(CHALICE,"Everflowing Chalice","",ART|ROCK|XX,0,0,0,3) \
X(PRISM,"Pentad Prism","2",ART|SUNB,0,0,0,3) \
X(SCULPTOR,"Etherium Sculptor","1U",CR|ART,1,2,0,3.5) \
X(MECHANAUT,"Enthusiastic Mechanaut","UR",CR|ART,2,2,FLY,4.2) \
X(STAR,"Chromatic Star","1",ART,0,0,0,2.2) \
X(SPHERE,"Commander's Sphere","3",ART|ROCK,0,0,0,3) \
X(ARRAY,"Solar Array","3",ART|ROCK,0,0,0,3.4) \
X(CORNUCOPIA,"Astral Cornucopia","",ART|ROCK|XX,0,0,0,3) \
X(CRAWLER,"Crystalline Crawler","4",CR|ART|SUNB,1,1,0,3.5) \
X(AUTOGEN,"Empowered Autogenerator","4",ART|ROCK,0,0,0,4) \
X(RELIC,"Relic of Legends","3",ART|ROCK,0,0,0,3.6) \
X(MINDSTONE,"Mind Stone","2",ART|ROCK,0,0,0,3) \
X(BARRELS,"Barrels of Blasting Jelly","1",ART,0,0,0,1.6) \
X(CLOUDKEY,"Cloud Key","3",ART,0,0,0,3.2) \
X(TALISMAN,"Talisman of Conviction","2",ART|ROCK,0,0,0,3) \
X(HART,"Burnished Hart","3",CR|ART,2,2,0,3) \
/* engines */ \
X(INSPIRIT,"Inspirit, Flagship Vessel","WUR",ART|LEG|SHIP,5,5,0,6) \
X(UTHROS,"Uthros Research Craft","2U",ART|SHIP,0,8,0,6) \
X(CORETAPPER,"Coretapper","2",CR|ART,1,1,0,3.6) \
X(OVERSEER,"Steel Overseer","2",CR|ART,1,1,0,4) \
X(CONDUCTOR,"Surge Conductor","3",CR|ART,3,2,0,6) \
X(TEKUTHAL,"Tekuthal, Inquiry Dominus","2UU",CR|LEG,3,5,FLY,7) \
X(PEACEMAKER,"Patrolling Peacemaker","2W",CR|ART,0,0,0,5) \
X(SEEDSHARK,"Chrome Host Seedshark","2U",CR,2,4,FLY,5.5) \
X(STRIONIC,"Strionic Resonator","2",ART,0,0,0,3.6) \
X(LITHOFORM,"Lithoform Engine","4",ART|LEG,0,0,0,4) \
X(METAMORPH,"Phyrexian Metamorph","3P",CR|ART,0,0,0,4) \
X(SKATE,"Deepglow Skate","4U",CR,3,3,0,3) \
X(MOXITE,"Moxite Refinery","2",ART,0,0,0,2.4) \
X(THRUM,"Thrummingbird","1U",CR,1,1,FLY,3) \
X(FOUNDRY,"Golem Foundry","3",ART,0,0,0,2.8) \
X(FLUX,"Flux Channeler","2U",CR,2,2,0,5.5) \
X(PATROL,"North Pole Patrol","2U",CR,2,3,0,3.4) \
X(CATOWL,"Cat-Owl","3U",CR,3,3,FLY,3.6) \
X(PLANETARIUM,"Planetarium of Wan Shi Tong","6",ART|LEG,0,0,0,9) \
X(AUTOMATON,"Mindless Automaton","4",CR|ART,0,0,0,3) \
X(HELM,"Helm of the Host","4",ART|LEG|EQP,0,0,0,4) \
/* cards */ \
X(INSIGHT,"Insight Engine","2U",ART,0,0,0,8) \
X(JHOIRA,"Jhoira, Weatherlight Captain","2UR",CR|LEG,3,3,0,7.5) \
X(EMRY,"Emry, Lurker of the Loch","2U",CR|LEG,1,2,0,4) \
X(MONITOR,"Thought Monitor","6U",CR|ART,2,2,FLY,2.5) \
X(ORACLE,"Etched Oracle","4",CR|ART|SUNB,0,0,0,3) \
X(SENSOR,"Long-Range Sensor","2R",ART,0,0,0,4) \
X(ZUKO,"Zuko, Exiled Prince","3R",CR|LEG,4,3,0,5) \
X(GAMBIT,"Tezzeret's Gambit","3P",SOR,0,0,0,6) \
X(AUGURY,"Experimental Augury","1U",INS,0,0,0,3.4) \
X(THIRST,"Thirst for Knowledge","2U",INS,0,0,0,5.6) \
X(WLESSON,"Waterbending Lesson","3U",SOR,0,0,0,8) \
X(SURVEILLANCE,"Universal Surveillance","UUU",SOR|XX,0,0,0,0) \
X(TROPHY,"Trophy Mage","2U",CR,2,2,0,5) \
X(TRIBUTE,"Tribute Mage","2U",CR,2,2,0,4.6) \
X(INVENTOR,"Loyal Inventor","2U",CR,2,3,VIG,4) \
X(CPLAN,"Contentious Plan","1U",SOR,0,0,0,3) \
X(PROLOGUE,"Prologue to Phyresis","1U",INS,0,0,0,4.5) \
X(PULL,"Pull from Tomorrow","UU",INS|XX,0,0,0,0) \
X(DIVINATION,"Divination","2U",SOR,0,0,0,6) \
X(REUNION,"Cathartic Reunion","1R",SOR,0,0,0,4) \
X(THRILL,"Thrill of Possibility","1R",INS,0,0,0,3.4) \
X(FLASK,"Elsewhere Flask","2",ART,0,0,0,3.4) \
X(PIRACY,"Coastal Piracy","2UU",ENC,0,0,0,4) \
X(KATARA,"Katara, Bending Prodigy","2U",CR|LEG,2,3,0,3.5) \
X(IOVERSEER,"Inspiring Overseer","2W",CR,2,1,FLY,4.6) \
X(TEO,"Teo, Spirited Glider","3U",CR|LEG,1,4,FLY,3.8) \
X(LEAPER,"Geyser Leaper","4U",CR,4,3,FLY,4) \
X(SOLVE,"Solve the Equation","2U",SOR,0,0,0,3) \
X(LANTERN,"Soul-Guide Lantern","1",ART,0,0,0,2.4) \
X(SOKRATES,"Sokrates, Athenian Teacher","1WU",CR|LEG,0,4,DEF,3.5) \
X(EVIE,"Evie Frye","1U",CR|LEG,2,1,0,3.2) \
X(CONSIDER,"Consider","U",INS,0,0,0,3) \
/* interaction */ \
X(SWORDS,"Swords to Plowshares","W",INS|REM,0,0,0,0) \
X(PATH,"Path to Exile","W",INS|REM,0,0,0,0) \
X(TRANQ,"Tranquilize","1U",SOR|REM,0,0,0,0) \
X(DISPATCH,"Dispatch","W",INS|REM,0,0,0,0) \
X(ABSENCE,"Fateful Absence","1W",INS|REM,0,0,0,0) \
X(WARP,"Chaos Warp","2R",INS|REM,0,0,0,0) \
X(ALESSON,"Airbending Lesson","2W",INS|REM,0,0,0,0) \
X(VOLT,"Volt Charge","2R",INS|REM,0,0,0,0) \
X(SNOWB,"Rowdy Snowballers","2U",CR|REM,2,2,0,1.5) \
X(SANDSTORM,"Sandbenders' Storm","3W",INS|REM,0,0,0,0) \
X(FURY,"Misthios's Fury","1R",INS|REM,0,0,0,0) \
X(FLESSON,"Firebending Lesson","R",INS|REM,0,0,0,0) \
X(BUMIBASH,"Bumi Bash","3R",SOR|REM,0,0,0,0) \
X(DETAINED,"Detained by Legionnaires","1W",ENC|REM,0,0,0,0) \
X(GRASP,"Watery Grasp","U",ENC|REM,0,0,0,0) \
X(AANG,"Aang, the Last Airbender","3W",CR|LEG|REM,3,2,FLY,2.6) \
X(GSTAFF,"Glider Staff","2W",ART|EQP|REM,0,0,0,1.5) \
X(METEOR,"Meteor Sword","7",ART|EQP|REM,0,0,0,2) \
X(ANGEL,"Angel of the Ruins","5WW",CR|ART|REM,5,7,FLY,7) \
X(NEGATE,"Negate","1U",INS|CTRS,0,0,0,0) \
X(SWANSONG,"Swan Song","U",INS|CTRS,0,0,0,0) \
X(CSPELL,"Counterspell","UU",INS|CTRS,0,0,0,0) \
X(REVERSAL,"Narset's Reversal","UU",INS|CTRS,0,0,0,0) \
X(RIPPLES,"Ripples of Potential","1U",INS,0,0,0,0) \
X(STAND,"Make a Stand","2W",INS,0,0,0,0) \
X(CANNON,"Lux Cannon","4",ART,0,0,0,5.5) \
X(EXTINCTION,"Organic Extinction","8WW",SOR|WIPE,0,0,0,0) \
X(STARFALL,"Starfall Invocation","3WW",SOR|WIPE,0,0,0,0) \
X(FUMIGATE,"Fumigate","3WW",SOR|WIPE,0,0,0,0) \
X(OUTBURST,"Planar Outburst","3WW",SOR|WIPE,0,0,0,0) \
X(CHAINR,"Chain Reaction","2RR",SOR|WIPE,0,0,0,0) \
X(CLEANSING,"Planar Cleansing","3WWW",SOR|WIPE,0,0,0,0) \
X(GALE,"Aether Gale","3UU",SOR|WIPE,0,0,0,0) \
X(DEFENSE,"Resourceful Defense","2W",ENC,0,0,0,3) \
X(EXCAVATION,"Meticulous Excavation","W",ENC,0,0,0,1.6) \
X(WAKE,"Wake the Past","5RW",SOR,0,0,0,0) \
X(WALKER,"Hangarback Walker","",CR|ART|XX,0,0,0,1) \
X(GEARHULK,"Torrential Gearhulk","4UU",CR|ART|FLSH,5,6,0,5) \
/* closers and attackers */ \
X(REACTOR,"Darksteel Reactor","4",ART|INDES,0,0,0,8) \
X(ARTILLERY,"Lux Artillery","4",ART,0,0,0,5) \
X(FORGE,"Titan Forge","3",ART,0,0,0,5) \
X(TITAN,"Depthshaker Titan","5RR",CR|ART,5,5,0,7) \
X(AWAKENER,"Cyberdrive Awakener","5U",CR|ART,4,4,FLY,7) \
X(CANNONEER,"Kappa Cannoneer","5U",CR|ART,4,4,WARD,9) \
X(ALIBOU,"Alibou, Ancient Witness","3RW",CR|ART|LEG,4,5,0,8) \
X(FIREWEAVER,"Reckless Fireweaver","1R",CR,1,3,0,4) \
X(THULK,"Threefold Thunderhulk","7",CR|ART,0,0,0,8) \
X(ARBAAZ,"Arbaaz Mir","RW",CR|LEG,2,2,0,4) \
X(EMBODIMENT,"Embodiment of Fury","3R",CR,4,3,TRM,4.5) \
X(OPATTACK,"Overpowering Attack","3RR",SOR,0,0,0,0) \
X(BOMBARD,"Goblin Bombardment","1R",ENC,0,0,0,2) \
X(GAVEL,"Gavel of the Righteous","2",ART|EQP,0,0,0,4) \
X(GAUNTLET,"Assassin Gauntlet","2U",ART|EQP,0,0,0,2.6) \
X(DRAGSTER,"Ovalchase Dragster","4",ART|VEH,6,1,TRM|HASTE,4) \
X(BRUTESUIT,"Brute Suit","3",ART|VEH,4,3,VIG,3.4) \
X(ADRESTIA,"Adrestia","3",ART|VEH|LEG,4,3,0,3.4) \
X(HOOKBLADE,"Hookblade","1W",ART|EQP,0,0,0,2.4) \
X(CWINGS,"Cobbled Wings","2",ART|EQP,0,0,0,2) \
X(WINGSPAN,"Astral Wingspan","4U",ENC,0,0,0,4.4) \
X(ENIGMA,"Enter the Enigma","U",SOR,0,0,0,3) \
X(FASCENSION,"Firebender Ascension","1R",ENC,0,0,0,3.2) \
X(ESCARPMENT,"Escarpment Fortress","4W",CR,3,5,DEF|REACH,4) \
X(VIEWPOINT,"Towering Viewpoint","2",CR|ART,0,4,DEF|REACH,1.8) \
X(ASSDEN,"Assassin Den","3U",CR,2,4,DEF,2.6) \
X(BLACKSMITH,"Settlement Blacksmith","2W",CR,3,3,0,2.4) \
X(FWATERB,"Flexible Waterbender","3U",CR,2,5,VIG,3) \
X(FALLCIV,"Fall of the First Civilization","2W",ENC,0,0,0,5) \
X(SEEKER,"Knowledge Seeker","1U",CR,2,1,VIG,2.2) \
X(MOMO,"Momo, Playful Pet","W",CR|LEG,1,1,FLY|VIG,1.6) \
X(GLIDERK,"Glider Kids","2W",CR,2,3,FLY,2.8) \
X(RAVEN,"Keen-Eyed Raven","2W",CR,2,2,FLY,2.8) \
X(BOARQ,"Boar-q-pine","2R",CR,2,2,0,2.6) \
X(EZIO,"Ezio, Brash Novice","1R",CR|LEG,1,1,0,1.8) \
X(KWARRIORS,"Kyoshi Warriors","3W",CR,3,3,0,3) \
X(FTELLER,"Forecasting Fortune Teller","1U",CR,1,3,0,2.8) \
X(MUSICIANS,"Wandering Musicians","3R",CR,2,5,0,2.6) \
X(SPYB,"Brotherhood Spy","1U",CR,1,3,0,1.4) \
X(RABAROO,"Rabaroo Troop","3WW",CR,3,5,0,3.2) \
X(LIZARD,"Mongoose Lizard","4RR",CR,5,6,MEN,4.2) \
X(PIANDAO,"Master Piandao","4W",CR|LEG,4,4,FS,3.4) \
X(VERGE,"Verge Rangers","2W",CR,3,3,FS,2.8) \
X(HBVET,"Hookblade Veteran","U",CR,1,2,0,1.5) \
X(LABYRINTH,"Labyrinth Adversary","3R",CR,4,3,TRM,3) \
X(DISCIPLE,"Deserter's Disciple","1R",CR,2,2,0,1.6) \
X(JOURNEY,"Aang's Journey","2",SOR,0,0,0,2.4) \
X(CLUEMAN,"Cunning Maneuver","1R",INS,0,0,0,1.8) \
X(BLANK,"(blank)","9WWUURR",SOR,0,0,0,0) \
/* tokens */ \
X(T_GOLEM9,"Golem 9/9","",CR|ART|TKN,9,9,0,8) \
X(T_GOLEM3,"Golem 3/3","",CR|ART|TKN,3,3,0,2.6) \
X(T_THOPTER,"Thopter","",CR|ART|TKN,1,1,FLY,1.3) \
X(T_INCUB,"Incubator","",ART|TKN,0,0,0,.3) \
X(T_PHYREX,"Phyrexian 0/0","",CR|ART|TKN,0,0,0,.5) \
X(T_GNOME,"Gnome","",CR|ART|TKN,1,1,0,1) \
X(T_BODY1,"1/1 body","",CR|TKN,1,1,0,.8) \
X(T_SOLDIER,"Soldier 2/2","",CR|TKN,2,2,0,1.5) \
X(T_CLUE,"Clue","",ART|TKN,0,0,0,1.6) \
X(T_LAND33,"Hasty land 3/3","",CR|TKN,3,3,HASTE|TRM,0) \
/* lands */ \
X(PLAINS,"Plains","",LAND|BASIC,0,0,0,0) X(ISLAND,"Island","",LAND|BASIC,0,0,0,0) X(MOUNTAIN,"Mountain","",LAND|BASIC,0,0,0,0) \
X(CTOWER,"Command Tower","",LAND,0,0,0,0) X(ADARKAR,"Adarkar Wastes","",LAND,0,0,0,0) X(SHIVAN,"Shivan Reef","",LAND,0,0,0,0) \
X(BFORGE,"Battlefield Forge","",LAND,0,0,0,0) X(SFALLS,"Sulfur Falls","",LAND,0,0,0,0) X(GFORTRESS,"Glacial Fortress","",LAND,0,0,0,0) \
X(CLIFFTOP,"Clifftop Retreat","",LAND,0,0,0,0) X(RSUMMIT,"Radiant Summit","",LAND,0,0,0,0) X(RPRAIRIE,"Rugged Prairie","",LAND,0,0,0,0) \
X(CBLUFFS,"Cascade Bluffs","",LAND,0,0,0,0) X(SKYCLOUD,"Skycloud Expanse","",LAND,0,0,0,0) X(ORCHARD,"Exotic Orchard","",LAND,0,0,0,0) \
X(SPIRE,"Spire of Industry","",LAND,0,0,0,0) X(SEAT,"Seat of the Synod","",LAND|ART,0,0,0,0) X(DEN,"Ancient Den","",LAND|ART,0,0,0,0) \
X(FURNACE,"Great Furnace","",LAND|ART,0,0,0,0) X(RUSTVALE,"Rustvale Bridge","",LAND|ART|INDES,0,0,0,0) X(RAZORTIDE,"Razortide Bridge","",LAND|ART|INDES,0,0,0,0) \
X(SILVERBLUFF,"Silverbluff Bridge","",LAND|ART|INDES,0,0,0,0) X(BASTION,"Karn's Bastion","",LAND,0,0,0,0) X(GARDENS,"The Mycosynth Gardens","",LAND,0,0,0,0) \
X(MONASTERY,"Mystic Monastery","",LAND,0,0,0,0) X(ANCESTRY,"Path of Ancestry","",LAND,0,0,0,0) X(RUIN,"Buried Ruin","",LAND,0,0,0,0) \
X(WILDS,"Evolving Wilds","",LAND,0,0,0,0) X(TERRAMORPHIC,"Terramorphic Expanse","",LAND,0,0,0,0) X(CITYSCAPE,"Vibrant Cityscape","",LAND,0,0,0,0) \
X(MASSIF,"Glittering Massif","",LAND,0,0,0,0) X(FARMLAND,"Irrigated Farmland","",LAND,0,0,0,0) X(SANDBAR,"Lonely Sandbar","",LAND,0,0,0,0) \
X(STEPPE,"Secluded Steppe","",LAND,0,0,0,0) X(QUARRY,"Stone Quarry","",LAND,0,0,0,0) X(COVE,"Tranquil Cove","",LAND,0,0,0,0) \
X(TENLIGHT,"Temple of Enlightenment","",LAND,0,0,0,0) X(TEPIPHANY,"Temple of Epiphany","",LAND,0,0,0,0) X(TTRIUMPH,"Temple of Triumph","",LAND,0,0,0,0) \
X(ENGINEROOM,"Airship Engine Room","",LAND,0,0,0,0) X(HQ,"Brotherhood Headquarters","",LAND,0,0,0,0) X(TEASHOP,"Jasmine Dragon Tea Shop","",LAND,0,0,0,0)
