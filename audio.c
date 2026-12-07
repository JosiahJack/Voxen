// audio.c - Audio System supporting .mp3 + .wav filetypes only, uses Windows WASAPI or Linux ALSA("default" to work on PulseAudio and PipeWire or ALSA + dmix).  Mixes synthesized sounds/music.
const char* audioLogs[LOGCNT] = {"logs/ghiran-2"/*0*/,"logs/steinberg-1"/*1*/,"logs/raines-1"/*2*/,"logs/sigmund-1"/*3*/,"logs/stevens-1"/*4*/,"shodan/shodan_youmychildren"/*5*/,""/*6*/,"logs/oconnel-1"/*7*/,"logs/honig-1"/*8*/,"logs/honig-2"/*9*/,"logs/stackhouse-1"/*10*/,"shodan/shodan_directivetocyborgf71"/*11*/,"logs/kirby-1"/*12*/,"logs/ozark-1"/*13*/,"logs/ghiran-1"/*14*/,
                                 "logs/darcy-1"/*15*/,"logs/blankenship-1"/*16*/,"logs/grossman-1"/*17*/,"logs/grossman-2"/*18*/,"logs/grossman-3"/*19*/,"shodan/shodan_laserisbeingreadied"/*20*/,"logs/stannek-2"/*21*/,"logs/anderczyk"/*22*/,"logs/endicott-1"/*23*/,"logs/wong-2"/*24*/,"logs/melville-1"/*25*/,"logs/baerga-1"/*26*/,"shodan/shodan_tocyborg43s"/*27*/,
                                 "logs/darcy-3"/*28*/,"logs/darcy-2"/*29*/,"logs/stannek-1"/*30*/,"logs/baerga-2"/*31*/,"shodan/shodan_energydrainmines"/*32*/,"shodan/shodan_drunkwithvisioniamgod"/*33*/,"logs/hayes-1"/*34*/,"logs/fortier-1"/*35*/,"logs/fortier-2"/*36*/,"logs/harvey-1"/*37*/,"logs/ghiran-3"/*38*/,"logs/ghiran-4"/*39*/,"logs/ghiran-5"/*40*/,
                                 "shodan/shodan_cyborg77e"/*41*/,"vox/vox_relay428failure"/*42*/,"logs/aubrey-1"/*43*/,"logs/aubrey-2"/*44*/,"logs/wong-1"/*45*/,"logs/macleod-1"/*46*/,"logs/sabo-1"/*47*/,"logs/macleod-2"/*48*/,"logs/macleod-3"/*49*/,"logs/diego-1"/*50*/,"logs/schuler-1"/*51*/,"logs/travers-3"/*52*/,"logs/travers-4"/*53*/,"logs/travers-2"/*54*/,
                                 "logs/kell-1"/*55*/, "logs/kell-2"/*56*/,"logs/travers-1"/*57*/, "shodan/shodan_cyborg65v"/*58*/,"logs/mcdaniel-1"/*59*/,"logs/mcdaniel-2"/*60*/,"logs/parovski-3"/*61*/,"logs/perry-1"/*62*/,"logs/koufax-1"/*63*/,"logs/wilkinson-1"/*64*/,"logs/diego-2"/*65*/,"shodan/shodan_grovesteps"/*66*/, "logs/aaron-1"/*67*/,"logs/aaron-2"/*68*/,
                                 "logs/diego-3"/*69*/,"logs/aaron-3"/*70*/,"logs/hessman-1"/*71*/,"logs/richie-1"/*72*/,"logs/schuler-2"/*73*/,"logs/schuler-3"/*74*/,"logs/schuler-4"/*75*/,"logs/hessman-2"/*76*/,"shodan/shodan_learnchildren"/*77*/,"shodan/shodan_level8layout"/*78*/,"logs/stevens-2"/*79*/,"logs/diego-4"/*80*/,"shodan/shodan_gaurdthrone"/*81*/,
                                 "logs/ghiran-6"/*82*/,"shodan/shodan1"/*83*/,"logs/rebecca-1"/*84*/,"shodan/shodan_whoareyou"/*85*/,"shodan/shodan_insectloose_plansforearth"/*86*/,"logs/parovski-1"/*87*/,"logs/parovski-2"/*88*/,"shodan/shodan_quietstation"/*89*/,"logs/rebecca-3"/*90*/,"shodan/shodan_iwilldownloadmyself"/*91*/,"shodan/shodan_imonthebridge"/*92*/,
                                 "logs/rebecca-4"/*93*/, "shodan/shodan_enjoyyourvictory"/*94*/,"cyborgs/ediego_dontkeepmewaiting"/*95*/,"shodan/shodan_youdestroyedmystation"/*96*/,"shodan/shodan_nomoretransmissions"/*97*/,"shodan/shodan_doyouthinkshecanhelp"/*98*/,"shodan/shodan_ceasepestering"/*99*/,"shodan/shodan_morrisbrocailisadolt"/*100*/,
                                 "shodan/shodan_shecanthelp"/*101*/,""/*102*/,""/*103*/,""/*104*/,""/*105*/,""/*106*/,""/*107*/,""/*108*/,"hud/vmailalert"/*109*/,""/*110*/,""/*111*/,"shodan/shodan_thankyou"/*112*/,"hud/vmailalert"/*113*/,""/*114*/,"hud/vmailalert"/*115*/,"hud/vmailalert"/*116*/,""/*117*/,"hud/vmailalert"/*118*/,"hud/vmailalert"/*119*/,""/*120*/,""/*121*/,
                                 ""/*122*/,""/*123*/,""/*124*/,""/*125*/,""/*126*/,""/*127*/,""/*128*/,""/*129*/,""/*130*/,""/*131*/,""/*132*/};
FootStepType GetFootstepTypeForPrefab(i32 pid) {
    static FootStepType table[530]; static i32 initialized = 0;
    if (!initialized) {
        for (i32 i=0;i<530;++i){ table[i] = FSTP_Plastic; }    typedef struct {i32 min,max;FootStepType type;} Range;
        const Range ranges[]={{0,0,FSTP_None},{21,22,FSTP_None},{2,10,FSTP_Squish},{98,100,FSTP_Squish},{110,110,FSTP_Squish},{13,18,FSTP_Metal2},{82,88,FSTP_Metal2},{23,40,FSTP_Plastic2},{48,49,FSTP_Plastic2},{53,53,FSTP_Plastic2},{64,66,FSTP_Sand},{94,96,FSTP_Grass},{101,109,FSTP_GrittyCrete},{111,111,FSTP_GrittyCrete},{144,148,FSTP_Vent},{131,134,FSTP_Metal},{1,1,FSTP_Glass},{19,19,FSTP_Glass},
                              {77,77,FSTP_Glass},{93,93,FSTP_Glass},{122,122,FSTP_Glass},{126,126,FSTP_Glass},{128,128,FSTP_Glass},{187,187,FSTP_Glass},{221,221,FSTP_Glass},{235,237,FSTP_Glass},{260,261,FSTP_Glass},{270,271,FSTP_Glass},{279,279,FSTP_Glass},{11,11,FSTP_Metpanel},{51,52,FSTP_Metpanel},{56,57,FSTP_Metpanel},{71,71,FSTP_Metpanel},{116,117,FSTP_Metpanel},{120,121,FSTP_Metpanel},{135,136,FSTP_Metpanel},{139,140,FSTP_Metpanel},
                              {204,207,FSTP_Metpanel},{458,460,FSTP_Metpanel},{477,479,FSTP_Metpanel},{12,12,FSTP_Marble},{61,61,FSTP_Marble},{72,73,FSTP_Marble},{76,76,FSTP_Marble},{280,287,FSTP_Marble},{20,20,FSTP_Wood2},{464,464,FSTP_Wood2},{472,476,FSTP_Wood2},{50,50,FSTP_Carpet},{70,70,FSTP_Carpet},{75,75,FSTP_Carpet},{54,55,FSTP_Gravel},{62,63,FSTP_Metal},{78,78,FSTP_Metal},{89,89,FSTP_Metal},{112,112,FSTP_Metal},{127,127,FSTP_Metal},
                              {129,129,FSTP_Metal},{137,138,FSTP_Metal},{141,143,FSTP_Metal},{189,189,FSTP_Metal},{196,196,FSTP_Metal},{208,220,FSTP_Metal},{222,230,FSTP_Metal},{238,240,FSTP_Metal},{292,301,FSTP_Metal},{305,305,FSTP_Metal},{461,461,FSTP_Metal},{463,463,FSTP_Metal},{500,500,FSTP_Metal},{516,516,FSTP_Metal},{525,526,FSTP_Metal},{74,74,FSTP_Plaster},{306,306,FSTP_Plaster},{79,79,FSTP_Grate},{130,130,FSTP_Grate},{231,231,FSTP_Grate},
                              {262,265,FSTP_Grate},{527,529,FSTP_Grate},{80,81,FSTP_Rubber},{124,125,FSTP_Rubber},{302,304,FSTP_Rubber},{97,97,FSTP_Water},{113,115,FSTP_Panel},{118,119,FSTP_Panel},{123,123,FSTP_Panel},{160,161,FSTP_Panel},{169,177,FSTP_Panel},{253,255,FSTP_Panel},{515,515,FSTP_Panel}};  i32 num_ranges = (i32)(sizeof(ranges) / sizeof(ranges[0]));
        for (i32 r=0;r<num_ranges;++r) { for (i32 i=ranges[r].min;i<=ranges[r].max && i<530;++i) { table[i]=ranges[r].type; } }
        initialized = 1;
    }
    if (pid<0 || pid>=530) { return FSTP_Plastic; } return table[pid];
}
static const char* const fsBase[] = {"","footsteps/Carpet/carpet_%s","footsteps/Concrete/concrete_%s","footsteps/Concrete Gritty/concrete_grit_%s","footsteps/Earth/earth_%s","footsteps/Earth/gravel_%s","","footsteps/Glass/glasssolid_%s","footsteps/Marble/marble_%s","footsteps/Metal/metal_%s","footsteps/Metal/metalgrate_%s","footsteps/Metal/metalsolid_%s","footsteps/Metal/metalthin_%s","footsteps/Panel/panel_%s",
                                     "footsteps/Plaster/plaster_%s","footsteps/Plastic/plastic_%s","footsteps/Plastic/plasticsolid_%s","footsteps/Rubber/rubber_%s","footsteps/Sand/sand_%s","footsteps/Squish/squish_%s","footsteps/Vent/vent_%s","footsteps/Water/water_%s","","footsteps/Wood/woodcrate_%s"};
const char* FsSound(FootStepType fstep, i32 kind) {
    static char buf[4][96]; static u32 n; i32 idx=(i32)fstep; if (idx<=0 || idx>=(i32)(sizeof(fsBase)/sizeof(fsBase[0]))) return "";
    static const char* const kindName[]={"step","jump","land"}; const char* nm = kindName[kind]; u32 first=1, count=(kind==FSK_STEP) ? 8 : 3;
         if (fstep==FSTP_Squish) { if (kind==FSK_STEP) count=16; }
    else if (fstep==FSTP_Vent)   { nm="step"; if (kind==FSK_JUMP) { first=2; count=2; } else { count=10; } }
    else if (fstep==FSTP_Water)  { if (kind==FSK_STEP) { nm="foot_step"; count=5; } else if (kind==FSK_JUMP) { nm="wade"; count=4; } else { nm="step"; first=6; } }
    char sfx[32]; sFormat(sfx,sizeof(sfx),"%s%d",nm,(i32)random_range_u32(first,first+count-1));
    char* p=buf[n++&3]; sFormat(p,sizeof(buf[0]),fsBase[idx],sfx); return p;
}
#define MP3_HDR_TEST_MPEG1(h)     ((h[1]) & 0x8)
static u8 g_scf_long[8][23]={{0},{12,12,12,12,12,12,16,20,24,28,32,40,48,56,64,76,90,2,2,2,2,2,0},{0},{6,6,6,6,6,6,8,10,12,14,16,18,22,26,32,38,46,54,62,70,76,36,0},{0},{4,4,4,4,4,4,6,6,8,8,10,12,16,20,24,28,34,42,50,54,76,158,0},{4,4,4,4,4,4,6,6,6,8,10,12,16,18,22,28,34,40,46,54,54,192,0},{4,4,4,4,4,4,6,6,8,10,12,16,20,24,30,38,46,56,68,84,102,26,0}};
static const u8 g_sfc_long_024[23] = { 6,6,6,6,6,6,8,10,12,14,16,20,24,28,32,38,46,52,60,68,58,54,0 };
static const u8 g_scf_partitions[3][28]={{6,5,5,5,6,5,5,5,6,5,7,3,11,10,0,0,7,7,7,0,6,6,6,3,8,8,5,0}, {8,9,6,12,6,9,9,9,6,9,12,6,15,18,0,0,6,15,12,0,6,12,9,6,6,18,9,0}, {9,9,6,12,9,9,9,9,9,9,12,6,18,18,0,0,12,12,12,0,12,9,9,6,15,12,9,0}};
static const i16 tabs[]={ 0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,785,785,785,785,784,784,784,784,513,513,513,513,513,513,513,513,256,256,256,256,256,256,256,256,256,256,256,256,256,256,256,256,-255,1313,1298,1282,785,785,785,785,784,784,784,784,769,769,769,769,256,256,256,256,256,256,256,256,256,256,256,256,256,256,256,256,290,288,-255,1313,1298,1282,769,769,769,769,529,529,529,529,529,529,529,529,528,528,528,528,528,528,528,528,512,512,512,512,512,512,512,512,290,288,-253,-318,-351,-367,785,785,785,785,784,784,784,784,769,769,769,769,256,256,256,256,256,256,256,256,256,256,256,256,256,256,256,256,819,818,547,547,275,275,275,275,561,560,515,546,289,274,288,258,
    -254,-287,1329,1299,1314,1312,1057,1057,1042,1042,1026,1026,784,784,784,784,529,529,529,529,529,529,529,529,769,769,769,769,768,768,768,768,563,560,306,306,291,259,-252,-413,-477,-542,1298,-575,1041,1041,784,784,784,784,769,769,769,769,256,256,256,256,256,256,256,256,256,256,256,256,256,256,256,256,-383,-399,1107,1092,1106,1061,849,849,789,789,1104,1091,773,773,1076,1075,341,340,325,309,834,804,577,577,532,532,516,516,832,818,803,816,561,561,531,531,515,546,289,289,288,258,-252,-429,-493,-559,1057,1057,1042,1042,529,529,529,529,529,529,529,529,784,784,784,784,769,769,769,769,512,512,512,512,512,512,512,512,-382,1077,-415,1106,1061,1104,849,849,789,789,1091,1076,1029,1075,834,834,597,581,340,340,339,324,804,833,532,532,832,772,818,803,817,787,816,771,290,290,290,290,288,258,
    -253,-349,-414,-447,-463,1329,1299,-479,1314,1312,1057,1057,1042,1042,1026,1026,785,785,785,785,784,784,784,784,769,769,769,769,768,768,768,768,-319,851,821,-335,836,850,805,849,341,340,325,336,533,533,579,579,564,564,773,832,578,548,563,516,321,276,306,291,304,259,-251,-572,-733,-830,-863,-879,1041,1041,784,784,784,784,769,769,769,769,256,256,256,256,256,256,256,256,256,256,256,256,256,256,256,256,-511,-527,-543,1396,1351,1381,1366,1395,1335,1380,-559,1334,1138,1138,1063,1063,1350,1392,1031,1031,1062,1062,1364,1363,1120,1120,1333,1348,881,881,881,881,375,374,359,373,343,358,341,325,791,791,1123,1122,-703,1105,1045,-719,865,865,790,790,774,774,1104,1029,338,293,323,308,-799,-815,833,788,772,818,803,816,322,292,307,320,561,531,515,546,289,274,288,258,
    -251,-525,-605,-685,-765,-831,-846,1298,1057,1057,1312,1282,785,785,785,785,784,784,784,784,769,769,769,769,512,512,512,512,512,512,512,512,1399,1398,1383,1367,1382,1396,1351,-511,1381,1366,1139,1139,1079,1079,1124,1124,1364,1349,1363,1333,882,882,882,882,807,807,807,807,1094,1094,1136,1136,373,341,535,535,881,775,867,822,774,-591,324,338,-671,849,550,550,866,864,609,609,293,336,534,534,789,835,773,-751,834,804,308,307,833,788,832,772,562,562,547,547,305,275,560,515,290,290,-252,-397,-477,-557,-622,-653,-719,-735,-750,1329,1299,1314,1057,1057,1042,1042,1312,1282,1024,1024,785,785,785,785,784,784,784,784,769,769,769,769,-383,1127,1141,1111,1126,1140,1095,1110,869,869,883,883,1079,1109,882,882,375,374,807,868,838,881,791,-463,867,822,368,263,852,837,836,-543,610,610,550,550,352,336,534,534,865,774,851,821,850,805,593,533,579,564,773,832,578,578,548,548,577,577,307,276,306,291,516,560,259,259,
    -250,-2107,-2507,-2764,-2909,-2974,-3007,-3023,1041,1041,1040,1040,769,769,769,769,256,256,256,256,256,256,256,256,256,256,256,256,256,256,256,256,-767,-1052,-1213,-1277,-1358,-1405,-1469,-1535,-1550,-1582,-1614,-1647,-1662,-1694,-1726,-1759,-1774,-1807,-1822,-1854,-1886,1565,-1919,-1935,-1951,-1967,1731,1730,1580,1717,-1983,1729,1564,-1999,1548,-2015,-2031,1715,1595,-2047,1714,-2063,1610,-2079,1609,-2095,1323,1323,1457,1457,1307,1307,1712,1547,1641,1700,1699,1594,1685,1625,1442,1442,1322,1322,-780,-973,-910,1279,1278,1277,1262,1276,1261,1275,1215,1260,1229,-959,974,974,989,989,-943,735,478,478,495,463,506,414,-1039,1003,958,1017,927,942,987,957,431,476,1272,1167,1228,-1183,1256,-1199,895,895,941,941,1242,1227,1212,1135,1014,1014,490,489,503,487,910,1013,985,925,863,894,970,955,1012,847,-1343,831,755,755,984,909,428,366,754,559,-1391,752,486,457,924,997,698,698,983,893,740,740,908,877,739,739,667,667,953,938,497,287,271,271,683,606,590,712,726,574,302,302,738,736,481,286,526,725,605,711,636,724,696,651,589,681,666,710,364,467,573,695,466,466,301,465,379,379,709,604,665,679,316,316,634,633,436,436,464,269,424,394,452,332,438,363,347,408,393,448,331,422,362,407,392,421,346,406,391,376,375,359,1441,1306,-2367,1290,-2383,1337,-2399,-2415,1426,1321,-2431,1411,1336,-2447,-2463,-2479,1169,1169,1049,1049,1424,1289,1412,1352,1319,-2495,1154,1154,1064,1064,1153,1153,416,390,360,404,403,389,344,374,373,343,358,372,327,357,342,311,356,326,1395,1394,1137,1137,1047,1047,1365,1392,1287,1379,1334,1364,1349,1378,1318,1363,792,792,792,792,1152,1152,1032,1032,1121,1121,1046,1046,1120,1120,1030,1030,-2895,1106,1061,1104,849,849,789,789,1091,1076,1029,1090,1060,1075,833,833,309,324,532,532,832,772,818,803,561,561,531,560,515,546,289,274,288,258,
    -250,-1179,-1579,-1836,-1996,-2124,-2253,-2333,-2413,-2477,-2542,-2574,-2607,-2622,-2655,1314,1313,1298,1312,1282,785,785,785,785,1040,1040,1025,1025,768,768,768,768,-766,-798,-830,-862,-895,-911,-927,-943,-959,-975,-991,-1007,-1023,-1039,-1055,-1070,1724,1647,-1103,-1119,1631,1767,1662,1738,1708,1723,-1135,1780,1615,1779,1599,1677,1646,1778,1583,-1151,1777,1567,1737,1692,1765,1722,1707,1630,1751,1661,1764,1614,1736,1676,1763,1750,1645,1598,1721,1691,1762,1706,1582,1761,1566,-1167,1749,1629,767,766,751,765,494,494,735,764,719,749,734,763,447,447,748,718,477,506,431,491,446,476,461,505,415,430,475,445,504,399,460,489,414,503,383,474,429,459,502,502,746,752,488,398,501,473,413,472,486,271,480,270,-1439,-1455,1357,-1471,-1487,-1503,1341,1325,-1519,1489,1463,1403,1309,-1535,1372,1448,1418,1476,1356,1462,1387,-1551,1475,1340,1447,1402,1386,-1567,1068,1068,1474,1461,455,380,468,440,395,425,410,454,364,467,466,464,453,269,409,448,268,432,1371,1473,1432,1417,1308,1460,1355,1446,1459,1431,1083,1083,1401,1416,1458,1445,1067,1067,1370,1457,1051,1051,1291,1430,1385,1444,1354,1415,1400,1443,1082,1082,1173,1113,1186,1066,1185,1050,-1967,1158,1128,1172,1097,1171,1081,-1983,1157,1112,416,266,375,400,1170,1142,1127,1065,793,793,1169,1033,1156,1096,1141,1111,1155,1080,1126,1140,898,898,808,808,897,897,792,792,1095,1152,1032,1125,1110,1139,1079,1124,882,807,838,881,853,791,-2319,867,368,263,822,852,837,866,806,865,-2399,851,352,262,534,534,821,836,594,594,549,549,593,593,533,533,848,773,579,579,564,578,548,563,276,276,577,576,306,291,516,560,305,305,275,259,
    -251,-892,-2058,-2620,-2828,-2957,-3023,-3039,1041,1041,1040,1040,769,769,769,769,256,256,256,256,256,256,256,256,256,256,256,256,256,256,256,256,-511,-527,-543,-559,1530,-575,-591,1528,1527,1407,1526,1391,1023,1023,1023,1023,1525,1375,1268,1268,1103,1103,1087,1087,1039,1039,1523,-604,815,815,815,815,510,495,509,479,508,463,507,447,431,505,415,399,-734,-782,1262,-815,1259,1244,-831,1258,1228,-847,-863,1196,-879,1253,987,987,748,-767,493,493,462,477,414,414,686,669,478,446,461,445,474,429,487,458,412,471,1266,1264,1009,1009,799,799,-1019,-1276,-1452,-1581,-1677,-1757,-1821,-1886,-1933,-1997,1257,1257,1483,1468,1512,1422,1497,1406,1467,1496,1421,1510,1134,1134,1225,1225,1466,1451,1374,1405,1252,1252,1358,1480,1164,1164,1251,1251,1238,1238,1389,1465,-1407,1054,1101,-1423,1207,-1439,830,830,1248,1038,1237,1117,1223,1148,1236,1208,411,426,395,410,379,269,1193,1222,1132,1235,1221,1116,976,976,1192,1162,1177,1220,1131,1191,963,963,-1647,961,780,-1663,558,558,994,993,437,408,393,407,829,978,813,797,947,-1743,721,721,377,392,844,950,828,890,706,706,812,859,796,960,948,843,934,874,571,571,-1919,690,555,689,421,346,539,539,944,779,918,873,932,842,903,888,570,570,931,917,674,674,-2575,1562,-2591,1609,-2607,1654,1322,1322,1441,1441,1696,1546,1683,1593,1669,1624,1426,1426,1321,1321,1639,1680,1425,1425,1305,1305,1545,1668,1608,1623,1667,1592,1638,1666,1320,1320,1652,1607,1409,1409,1304,1304,1288,1288,1664,1637,1395,1395,1335,1335,1622,1636,1394,1394,1319,1319,1606,1621,1392,1392,1137,1137,1137,1137,345,390,360,375,404,373,1047,-2751,-2767,-2783,1062,1121,1046,-2799,1077,-2815,1106,1061,789,789,1105,1104,263,355,310,340,325,354,352,262,339,324,1091,1076,1029,1090,1060,1075,833,833,788,788,1088,1028,818,818,803,803,561,561,531,531,816,771,546,546,289,274,288,258,
    -253,-317,-381,-446,-478,-509,1279,1279,-811,-1179,-1451,-1756,-1900,-2028,-2189,-2253,-2333,-2414,-2445,-2511,-2526,1313,1298,-2559,1041,1041,1040,1040,1025,1025,1024,1024,1022,1007,1021,991,1020,975,1019,959,687,687,1018,1017,671,671,655,655,1016,1015,639,639,758,758,623,623,757,607,756,591,755,575,754,559,543,543,1009,783,-575,-621,-685,-749,496,-590,750,749,734,748,974,989,1003,958,988,973,1002,942,987,957,972,1001,926,986,941,971,956,1000,910,985,925,999,894,970,-1071,-1087,-1102,1390,-1135,1436,1509,1451,1374,-1151,1405,1358,1480,1420,-1167,1507,1494,1389,1342,1465,1435,1450,1326,1505,1310,1493,1373,1479,1404,1492,1464,1419,428,443,472,397,736,526,464,464,486,457,442,471,484,482,1357,1449,1434,1478,1388,1491,1341,1490,1325,1489,1463,1403,1309,1477,1372,1448,1418,1433,1476,1356,1462,1387,-1439,1475,1340,1447,1402,1474,1324,1461,1371,1473,269,448,1432,1417,1308,1460,-1711,1459,-1727,1441,1099,1099,1446,1386,1431,1401,-1743,1289,1083,1083,1160,1160,1458,1445,1067,1067,1370,1457,1307,1430,1129,1129,1098,1098,268,432,267,416,266,400,-1887,1144,1187,1082,1173,1113,1186,1066,1050,1158,1128,1143,1172,1097,1171,1081,420,391,1157,1112,1170,1142,1127,1065,1169,1049,1156,1096,1141,1111,1155,1080,1126,1154,1064,1153,1140,1095,1048,-2159,1125,1110,1137,-2175,823,823,1139,1138,807,807,384,264,368,263,868,838,853,791,867,822,852,837,866,806,865,790,-2319,851,821,836,352,262,850,805,849,-2399,533,533,835,820,336,261,578,548,563,577,532,532,832,772,562,562,547,547,305,275,560,515,290,290,288,258};
static const u8 tab32[]={130,162,193,209,44,28,76,140,9,9,9,9,9,9,9,9,190,254,222,238,126,94,157,157,109,61,173,205}; static const u8 tab33[]={252,236,220,204,188,172,156,140,124,108,92,76,60,44,28,12};
static const i16 tabindex[2*16]={0,32,64,98,0,132,180,218,292,364,426,538,648,746,0,1126,1460,1460,1460,1460,1460,1460,1460,1460,1842,1842,1842,1842,1842,1842,1842,1842};
static const float g_sec[24]={10.19000816f,0.50060302f,0.50241929f,3.40760851f,0.50547093f,0.52249861f,2.05778098f,0.51544732f,0.56694406f,1.48416460f,0.53104258f,0.64682180f,1.16943991f,0.55310392f,0.78815460f,0.97256821f,0.58293498f,1.06067765f,0.83934963f,0.62250412f,1.72244716f,0.74453628f,0.67480832f,5.10114861f};
static const float g_win[]={ -1,26,-31,208,218,401,-519,2063,2000,4788,-5517,7134,5959,35640,-39336,74992,-1,24,-35,202,222,347,-581,2080,1952,4425,-5879,7640,5288,33791,-41176,74856,-1,21,-38,196,225,294,-645,2087,1893,4063,-6237,8092,4561,31947,-43006,74630,-1,19,-41,190,227,244,-711,2085,1822,3705,-6589,8492,3776,30112,-44821,74313,-1,17,-45,183,228,197,-779,2075,1739,3351,-6935,8840,2935,28289,-46617,73908,-1,16,-49,176,228,153,-848,2057,1644,3004,-7271,9139,2037,26482,-48390,73415,-2,14,-53,169,227,111,-919,2032,1535,2663,-7597,9389,1082,24694,-50137,72835,-2,13,-58,161,224,72,-991,2001,1414,2330,-7910,9592,70,22929,-51853,72169,-2,11,-63,154,221,36,-1064,1962,1280,2006,-8209,9750,-998,21189,-53534,71420,-2,10,-68,147,215,2,-1137,1919,1131,1692,-8491,9863,-2122,19478,-55178,70590,-3,9,-73,139,208,-29,-1210,1870,970,1388,-8755,9935,-3300,17799,-56778,69679,-3,8,-79,132,200,-57,-1283,1817,794,1095,-8998,9966,-4533,16155,-58333,68692,-4,7,-85,125,189,-83,-1356,1759,605,814,-9219,9959,-5818,14548,-59838,67629,-4,7,-91,117,177,-106,-1428,1698,402,545,-9416,9916,-7154,12980,-61289,66494,-5,6,-97,111,163,-127,-1498,1634,185,288,-9585,9838,-8540,11455,-62684,65290};
typedef struct { i32 frame_bytes, channels, sample_rate, layer; } mp3dec_frame_info;
typedef struct { const u8 *buf; i32 pos, limit; } mp3_bs;
typedef struct { const u8 *sfbtab; u16 part_23_length, big_values, scalefac_compress; u8 global_gain, block_type, mixed_block_flag, n_long_sfb, n_short_sfb, table_select[3], region_count[3], subblock_gain[3], preflag, scalefac_scale, count1_table, scfsi; } mp3L3_gr_info; 
typedef struct { mp3_bs bs; u8 maindata[511 + 2304]; mp3L3_gr_info gr_info[4]; float grbuf[2][576], scf[40], syn[18 + 15][2 * 32]; u8 ist_pos[2][39]; } mp3dec_scratch;
typedef struct { float mdct_overlap[2][9 * 32], qmf_state[15 * 2 * 32]; i32 reserv; u8 header[4], reserv_buf[511]; mp3dec_scratch scratch; } mp3dec;
typedef struct { mp3dec decoder; u32 channels, sampleRate, mp3FChan, mp3FrameSampleRate, pcmFConsInMP3F, pcmFRemInMP3F, delayInPCMFrames, paddingInPCMFrames; void *pUserData; u8 pcmFrames[sizeof(float) * (1152 * 2)]; u64 currentPCMFrame, streamCursor, streamLength, streamStartOffset, totalPCMFrameCount; bool atEnd; size_t dataSize, dataCapacity, dataConsumed; u8 *pData; } mp3;
static u32 mp3_bs_get_bits(mp3_bs *bs, i32 n) { u32 next, cache = 0, s = bs->pos & 7; i32 shl = n + s; const u8 *p = bs->buf + (bs->pos >> 3); if ((bs->pos += n) > bs->limit) {return 0;} next = *p++ & (255 >> s); while ((shl -= 8) > 0) { cache |= next << shl; next = *p++; } return cache | (next >> -shl); }
static int mp3_hdr_compare(const u8 *h1, const u8 *h2) { i32 bitrate_idx = ((h2[2]) >> 4); return (h2[0] == 0xff && ((h2[1] & 0xF0) == 0xf0 || (h2[1] & 0xFE) == 0xe2) && (((h2[1]) >> 1) & 3) != 0 && bitrate_idx != 0 && bitrate_idx != 15 && ((((h2[2]) >> 2) & 3) != 3)) && ((h1[1] ^ h2[1]) & 0xFE) == 0 && ((h1[2] ^ h2[2]) & 0xC) == 0; }
static unsigned mp3_hdr_bitrate_kbps(const u8 *h) { static u8 halfr[2][3][15]={ {{0,4,8,12,16,20,24,28,32,40,48,56,64,72,80},{0,4,8,12,16,20,24,28,32,40,48,56,64,72,80},{0,16,24,28,32,40,48,56,64,72,80,88,96,112,128}},{{0,16,20,24,28,32,40,48,56,64,80,96,112,128,160},{0,16,24,28,32,40,48,56,64,80,96,112,128,160,192},{0,16,32,48,64,80,96,112,128,144,160,176,192,208,224}} }; return 2 * halfr[!!MP3_HDR_TEST_MPEG1(h)][((h[1] >> 1) & 3) - 1][(h[2] >> 4)]; }
static unsigned mp3_hdr_sample_rate_hz(const u8 *h) { static const unsigned g_hz[3] = {44100, 48000, 32000}; return g_hz[((h[2] >> 2) & 3)] >> (i32)!MP3_HDR_TEST_MPEG1(h) >> (i32)!(h[1] & 0x10)/*test not mpeg25*/; }
static unsigned mp3_hdr_frame_samples(const u8 *h) { return ((h[1] & 6) == 6) ? 384 : (1152 >> (i32)((h[1] & 14) == 2)/*is frame 576*/); }
static int mp3_hdr_frame_bytes(const u8 *h) { i32 fb = mp3_hdr_frame_samples(h) * mp3_hdr_bitrate_kbps(h) * 125 / mp3_hdr_sample_rate_hz(h); if (((h[1] & 6) == 6)/*is layer 1*/) fb &= ~3; return fb; }
static __attribute__((noinline)) i32 mp3L3_read_side_info(mp3_bs *bs, mp3L3_gr_info *gr, const u8 *hdr) {
    unsigned tables,scfsi=0; i32 main_data_begin,part_23_sum = 0, gr_count = (((hdr[3]) & 0xC0) == 0xC0)/*is mono*/ ? 1 : 2, sr_idx=((((hdr[2]) >> 2) & 3) + (((hdr[1]>>3)&1)+((hdr[1]>>4)&1))*3); sr_idx-=(sr_idx!=0); if (MP3_HDR_TEST_MPEG1(hdr)) { gr_count*=2; main_data_begin=mp3_bs_get_bits(bs,9); scfsi=mp3_bs_get_bits(bs,7+gr_count); } else main_data_begin = mp3_bs_get_bits(bs,8+gr_count)>>gr_count;
    static u8 scf_short[8][40]={{4,4,4,4,4,4,4,4,4,6,6,6,8,8,8,10,10,10,12,12,12,14,14,14,18,18,18,24,24,24,30,30,30,40,40,40,18,18,18,0},{8,8,8,8,8,8,8,8,8,12,12,12,16,16,16,20,20,20,24,24,24,28,28,28,36,36,36,2,2,2,2,2,2,2,2,2,26,26,26,0},{4,4,4,4,4,4,4,4,4,6,6,6,6,6,6,8,8,8,10,10,10,14,14,14,18,18,18,26,26,26,32,32,32,42,42,42,18,18,18,0 },{4,4,4,4,4,4,4,4,4,6,6,6,8,8,8,10,10,10,12,12,12,14,14,14,18,18,18,24,24,24,32,32,32,44,44,44,12,12,12,0 }, { 4,4,4,4,4,4,4,4,4,6,6,6,8,8,8,10,10,10,12,12,12,14,14,14,18,18,18,24,24,24,30,30,30,40,40,40,18,18,18,0 },{4,4,4,4,4,4,4,4,4,4,4,4,6,6,6,8,8,8,10,10,10,12,12,12,14,14,14,18,18,18,22,22,22,30,30,30,56,56,56,0},{4,4,4,4,4,4,4,4,4,4,4,4,6,6,6,6,6,6,10,10,10,12,12,12,14,14,14,16,16,16,20,20,20,26,26,26,66,66,66,0},{4,4,4,4,4,4,4,4,4,4,4,4,6,6,6,8,8,8,12,12,12,16,16,16,20,20,20,26,26,26,34,34,34,42,42,42,12,12,12,0}};
    static u8 scf_mixed[8][40]={{6,6,6,6,6,6,6,6,6,8,8,8,10,10,10,12,12,12,14,14,14,18,18,18,24,24,24,30,30,30,40,40,40,18,18,18,0},{12,12,12,4,4,4,8,8,8,12,12,12,16,16,16,20,20,20,24,24,24,28,28,28,36,36,36,2,2,2,2,2,2,2,2,2,26,26,26,0},{6,6,6,6,6,6,6,6,6,6,6,6,8,8,8,10,10,10,14,14,14,18,18,18,26,26,26,32,32,32,42,42,42,18,18,18,0},{6,6,6,6,6,6,6,6,6,8,8,8,10,10,10,12,12,12,14,14,14,18,18,18,24,24,24,32,32,32,44,44,44,12,12,12,0},{6,6,6,6,6,6,6,6,6,8,8,8,10,10,10,12,12,12,14,14,14,18,18,18,24,24,24,30,30,30,40,40,40,18,18,18,0},{4,4,4,4,4,4,6,6,4,4,4,6,6,6,8,8,8,10,10,10,12,12,12,14,14,14,18,18,18,22,22,22,30,30,30,56,56,56,0},{4,4,4,4,4,4,6,6,4,4,4,6,6,6,6,6,6,10,10,10,12,12,12,14,14,14,16,16,16,20,20,20,26,26,26,66,66,66,0},{4,4,4,4,4,4,6,6,4,4,4,6,6,6,8,8,8,12,12,12,16,16,16,20,20,20,26,26,26,34,34,34,42,42,42,12,12,12,0}};
    do {
        if ((((hdr[3]) & 0xC0) == 0xC0)/*is mono*/) scfsi <<= 4;
        gr->part_23_length=(u16)mp3_bs_get_bits(bs,12); part_23_sum+=gr->part_23_length; gr->big_values=(u16)mp3_bs_get_bits(bs,9); if (gr->big_values>288) return -1; gr->global_gain=(u8)mp3_bs_get_bits(bs,8); gr->scalefac_compress=(u16)mp3_bs_get_bits(bs,MP3_HDR_TEST_MPEG1(hdr)?4:9); gr->sfbtab=g_scf_long[sr_idx]; gr->n_long_sfb=22; gr->n_short_sfb = 0;
        if (mp3_bs_get_bits(bs,1)) {
            gr->block_type=(u8)mp3_bs_get_bits(bs,2); if(!gr->block_type){return -1;} gr->mixed_block_flag=(u8)mp3_bs_get_bits(bs,1); gr->region_count[0]=7; gr->region_count[1]=255;
            if (gr->block_type == 2) { scfsi&=0xF0F; if (!gr->mixed_block_flag) { gr->region_count[0] = 8; gr->sfbtab = scf_short[sr_idx]; gr->n_long_sfb = 0; gr->n_short_sfb = 39; } else { gr->sfbtab = scf_mixed[sr_idx]; gr->n_long_sfb = MP3_HDR_TEST_MPEG1(hdr) ? 8 : 6; gr->n_short_sfb = 30; } } tables = mp3_bs_get_bits(bs,10) << 5;
            gr->subblock_gain[0]=(u8)mp3_bs_get_bits(bs,3); gr->subblock_gain[1]=(u8)mp3_bs_get_bits(bs,3); gr->subblock_gain[2]=(u8)mp3_bs_get_bits(bs,3);
        } else { gr->block_type=0; gr->mixed_block_flag=0; tables=mp3_bs_get_bits(bs,15); gr->region_count[0]=(u8)mp3_bs_get_bits(bs,4); gr->region_count[1]=(u8)mp3_bs_get_bits(bs,3); gr->region_count[2]=255; }
        gr->table_select[0]=(u8)(tables>>10); gr->table_select[1]=(u8)((tables>>5)&31); gr->table_select[2]=(u8)((tables)&31); gr->preflag=(u8)(MP3_HDR_TEST_MPEG1(hdr) ? mp3_bs_get_bits(bs,1) : (gr->scalefac_compress>=500)); gr->scalefac_scale=(u8)mp3_bs_get_bits(bs,1); gr->count1_table=(u8)mp3_bs_get_bits(bs,1); gr->scfsi=(u8)((scfsi>>12)&15); scfsi <<= 4; gr++;
    } while(--gr_count);    if(part_23_sum+bs->pos > bs->limit+main_data_begin*8){return -1;} return main_data_begin;
}
static __attribute__((noinline)) float mp3L3_ldexp_q2(float y, int exp_q2) { static const float g_expfrac[4]={0.000000000931322575f,0.000000000783145814f,0.000000000658544508f,0.000000000553767716f}; int e; do { e=vmin(30*4,exp_q2); y*=g_expfrac[e&3]*(1<<30>>(e>>2)); } while ((exp_q2-=e)>0); return y; }
static __attribute__((noinline)) void mp3L3_decode_scalefactors(const u8 *hdr, u8 *ist_pos, mp3_bs *bs, const mp3L3_gr_info *gr, float *scf, int ch) {
    const u8 *scf_partition=g_scf_partitions[!!gr->n_short_sfb+!gr->n_long_sfb]; u8 scf_size[4],iscf[40]; u8 *iscfp=iscf; int i,scf_shift=gr->scalefac_scale+1,gain_exp,scfsi=gr->scfsi; float gain; if (MP3_HDR_TEST_MPEG1(hdr)) { static const u8 g_scfc_decode[16]={0,1,2,3,12,5,6,7,9,10,11,13,14,15,18,19}; int part=g_scfc_decode[gr->scalefac_compress]; scf_size[1] = scf_size[0] = (u8)(part >> 2); scf_size[3] = scf_size[2] = (u8)(part&3); }
    else { static const u8 g_mod[6*4]={5,5,4,4,5,5,4,1,4,3,1,1,5,6,6,1,4,4,4,1,4,3,1,1}; int k, modprod, sfc, ist = ((hdr[3]) & 0x10)/*is stereo*/ && ch; sfc = gr->scalefac_compress>>ist; for (k=ist*3*4; sfc>=0; sfc-=modprod,k+=4) { for (modprod=1,i=3;i>=0;i--) {scf_size[i]=(u8)(sfc/modprod%g_mod[k+i]); modprod*=g_mod[k+i];} } scf_partition+=k; scfsi = -16; }
    for (i=0;i<4&&scf_partition[i];i++,scfsi*=2) { int cnt = scf_partition[i]; if (scfsi & 8) {mcpy(iscfp,ist_pos,cnt);} else { int bits=scf_size[i]; if(!bits){mset(iscfp,0,cnt); mset(ist_pos,0,cnt);} else {int max_scf=(scfsi<0)?((1<<bits)-1):-1; for (int k=0;k<cnt;k++) {int s=mp3_bs_get_bits(bs,bits); ist_pos[k] = (u8)(s == max_scf ? -1 : s); iscfp[k] = (u8)s; } } } ist_pos += cnt; iscfp += cnt; } iscfp[0] = iscfp[1] = iscfp[2] = 0;
    if(gr->n_short_sfb){int sh=3-scf_shift; for (i=0;i<gr->n_short_sfb;i+=3){iscf[gr->n_long_sfb+i+0]=(u8)(iscf[gr->n_long_sfb+i+0]+(gr->subblock_gain[0]<<sh)); iscf[gr->n_long_sfb+i+1]=(u8)(iscf[gr->n_long_sfb+i+1]+(gr->subblock_gain[1]<<sh)); iscf[gr->n_long_sfb+i+2]=(u8)(iscf[gr->n_long_sfb+i+2]+(gr->subblock_gain[2]<<sh));}}else if(gr->preflag){static const u8 g_preamp[10]={1,1,1,1,2,2,3,3,3,2}; for(i=0;i<10;i++){iscf[11+i]=(u8)(iscf[11+i]+g_preamp[i]);}}
    gain_exp = gr->global_gain + -1*4 - 210 - ((((hdr[3]) & 0xE0) == 0x60) /*is stereo*/ ? 2 : 0); gain=mp3L3_ldexp_q2(1<<((((255+-1*4-210)+3)&~3)/4),(((255+-1*4-210)+3)&~3)-gain_exp); for (i=0;i<(int)(gr->n_long_sfb+gr->n_short_sfb);i++) scf[i]=mp3L3_ldexp_q2(gain,iscf[i]<<scf_shift);
}
static inline float p43(int v){ return (v < 0 ? -1.0f : 1.0f) * (float)(vround(vpow(v < 0 ? (float)(-v) : (float)v,4.0f / 3.0f) * 1000000.0f) / 1000000.0f); }
static __attribute__((noinline)) float mp3L3_pow_43(int x) { if (x < 129) { return p43(x); } int mult=256; if(x<1024){mult=16; x<<=3;} int sign=2*x&64; float frac=(float)((x&63)-sign)/((x&~63)+sign); return p43((x + sign) >> 6) * (1.0f + frac * ((4.f / 3) + frac * (2.0f / 9))) * mult; }
static __attribute__((noinline)) void mp3L3_huffman(float *dst, mp3_bs *bs, const mp3L3_gr_info *gr_info, const float *scf, int layer3gr_limit) {
    float one=0.0f; int ireg=0,big_val_cnt=gr_info->big_values; const u8 *sfb=gr_info->sfbtab; const u8 *bs_next_ptr=bs->buf+bs->pos/8; u32 bs_cache=(((bs_next_ptr[0]*256u+bs_next_ptr[1])*256u+bs_next_ptr[2])*256u+bs_next_ptr[3])<<(bs->pos&7); int pairs_to_decode,np,bs_sh=(bs->pos&7)-8; bs_next_ptr+=4;
    static const u8 linb[]={0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1,2,3,4,6,8,10,13,4,5,6,7,8,9,11,13};
    while (big_val_cnt>0) {
        int tab_num=gr_info->table_select[ireg], sfb_cnt=gr_info->region_count[ireg++]; const i16 *codebook=tabs+tabindex[tab_num]; int linbits = linb[tab_num];
        if (linbits) {
            do {np=*sfb++/2; pairs_to_decode=vmin(big_val_cnt,np); one=*scf++;
                do {int j,w=5,leaf=codebook[(bs_cache>>(32-w))]; while (leaf<0){bs_cache<<=w; bs_sh+=w; w=leaf&7;leaf=codebook[(bs_cache>>(32-w))-(leaf>>3)];} bs_cache<<=(leaf>>8); bs_sh+=(leaf>>8);
                    for (j=0;j<2;j++,dst++,leaf>>=4){ int lsb=leaf&0xF; if(lsb==15){lsb+=(bs_cache>>(32-(linbits))); bs_cache<<=linbits; bs_sh+=linbits; while(bs_sh>=0){bs_cache|=(u32)*bs_next_ptr++<<bs_sh;bs_sh-=8;}; *dst = one * mp3L3_pow_43(lsb) * ((i32)bs_cache < 0 ? -1 : 1); } else { *dst = (bs_cache>>31 ? -p43(lsb) : p43(lsb)) * one; } bs_cache<<=(lsb?1:0); bs_sh+=(lsb?1:0);}while(bs_sh>=0){bs_cache|=(u32)*bs_next_ptr++<<bs_sh;bs_sh-=8;};
                } while(--pairs_to_decode);
            } while((big_val_cnt-=np)>0&&--sfb_cnt>=0);
        } else {
            do {np=*sfb++/2; pairs_to_decode=vmin(big_val_cnt,np); one=*scf++; do{int j,w=5,leaf=codebook[(bs_cache>>(32-w))]; while(leaf<0){bs_cache<<=w; bs_sh+=w; w=leaf&7;leaf=codebook[(bs_cache>>(32-w))-(leaf>>3)];} bs_cache<<=(leaf>>8); bs_sh+=(leaf>>8); for (j=0;j<2;j++,dst++,leaf>>=4) { int lsb=leaf&0xF; *dst = (bs_cache>>31 ? -p43(lsb) : p43(lsb)) * one; bs_cache<<=(lsb?1:0); bs_sh+=(lsb?1:0); } while (bs_sh>=0) { bs_cache|=(u32)*bs_next_ptr++<<bs_sh;bs_sh-=8; }; } while(--pairs_to_decode);
            } while((big_val_cnt-=np)>0&&--sfb_cnt>=0);
        }
    }
    for (np=1-big_val_cnt;;dst+=4) {
        const u8 *codebook_count1=(gr_info->count1_table)?tab33:tab32; int leaf=codebook_count1[(bs_cache>>28)]; if (!(leaf&8)) leaf=codebook_count1[(leaf>>3)+(bs_cache<<4>>(32-(leaf&3)))]; bs_cache<<=(leaf&7); bs_sh+=(leaf&7); if(((bs_next_ptr-bs->buf)*8-24+bs_sh)>layer3gr_limit)break;
        if(!--np) { np=*sfb++/2; if(!np) {break;} one=*scf++; }; if(leaf&(128>>0)){dst[0]=((i32)bs_cache<0)?-one:one; bs_cache<<=1; bs_sh+=1;} if(leaf&(128>>1)){dst[1]=((i32)bs_cache<0)?-one:one; bs_cache<<=1; bs_sh+=1;}
        if(!--np) { np=*sfb++/2; if(!np) {break;} one=*scf++; }; if(leaf&(128>>2)){dst[2]=((i32)bs_cache<0)?-one:one; bs_cache<<=1; bs_sh+=1;} if(leaf&(128>>3)){dst[3]=((i32)bs_cache<0)?-one:one; bs_cache<<=1; bs_sh+=1;} while(bs_sh>=0){bs_cache|=(u32)*bs_next_ptr++<<bs_sh;bs_sh-=8;};
    } bs->pos=layer3gr_limit;
}
static __attribute__((noinline)) void mp3L3_stereo_process(float *left, const u8 *ist_pos, const u8 *sfb, const u8 *hdr, int max_band[3], int mpeg2_sh) {
    static const float g_pan[7*2]={0,1,0.21132487f,0.78867513f,0.36602540f,0.63397460f,0.5f,0.5f,0.63397460f,0.36602540f,0.78867513f,0.21132487f,1,0}; unsigned i,max_pos=((hdr[1]) & 0x8)?7:64;
    for (i=0;sfb[i];i++){
        unsigned ipos=ist_pos[i];
        if ((int)i>max_band[i%3]&&ipos<max_pos){float kl,kr,s=((hdr[3]) & 0x20) ? 1.41421356f : 1; if(((hdr[1]) & 0x8)){kl=g_pan[2*ipos];kr=g_pan[2*ipos+1];}else{kl=1;kr=mp3L3_ldexp_q2(1,(ipos+1)>>1<<mpeg2_sh);if(ipos&1){kl=kr;kr=1;}}{int j; for(j=0;j<sfb[i];j++){left[j+576]=left[j]*kr*s; left[j]=left[j]*kl*s;}}}else if(((hdr[3]) & 0x20)){int j=0;float *r=left+576;for(;j<sfb[i];j++){float a=left[j],b=r[j];left[j]=a+b;r[j]=a-b;}}
        left+=sfb[i];
    }
}
static __attribute__((noinline)) void mp3L3_intensity_stereo(float *left, u8 *ist_pos, const mp3L3_gr_info *gr, const u8 *hdr) {
    int max_band[3],n_sfb=gr->n_long_sfb+gr->n_short_sfb,i,max_blocks=gr->n_short_sfb?3:1; { const float *rr=left+576; int ii,k; max_band[0]=max_band[1]=max_band[2]=-1; for (ii=0;ii<n_sfb;ii++){for(k=0;k<gr->sfbtab[ii];k+=2){if(rr[k]!=0||rr[k+1]!=0){max_band[ii%3]=ii;break;}}rr+=gr->sfbtab[ii];} } if (gr->n_long_sfb) max_band[0]=max_band[1]=max_band[2]=vmax(vmax(max_band[0],max_band[1]),max_band[2]);
    for (i=0;i<max_blocks;i++){ int default_pos = ((hdr[1]) & 0x8) ? 3 : 0, itop = n_sfb-max_blocks + i, prev = itop - max_blocks; ist_pos[itop] = (u8)(max_band[i] >= prev ? default_pos : ist_pos[prev]); } mp3L3_stereo_process(left,ist_pos,gr->sfbtab,hdr,max_band,gr[1].scalefac_compress&1);
}

static __attribute__((noinline)) void mp3L3_dct3_9(float *y) { float s1,s3,s5,s7,t0,t2,t4,s0=y[0],s2=y[2],s4=y[4],s6=y[6],s8=y[8]; t0=s0+s6*0.5f; s0-=s6; t4=(s4+s2)*0.93969262f; t2=(s8+s2)*0.76604444f; s6=(s4-s8)*0.17364818f; s4+=s8-s2; s2=s0-s4*0.5f; y[4]=s4+s0; s8=t0-t2+s6; s0=t0-t4+t2; s4=t0+t4-s6; s1=y[1]; s3=y[3]; s5=y[5]; s7=y[7]; s3*=0.86602540f; t0=(s5+s1)*0.98480775f; t4=(s5-s7)*0.34202014f; t2=(s1+s7)*0.64278761f; s1=(s1-s5-s7)*0.86602540f; s5=t0-s3-t2; s7=t4-s3-t0; s3=t4+s3-t2; y[0]=s4-s7; y[1]=s2+s1; y[2]=s0-s3; y[3]=s8+s5; y[5]=s8-s5; y[6]=s0+s3; y[7]=s2-s1; y[8]=s4+s7; }
static __attribute__((noinline)) void mp3L3_imdct36(float *grbuf, float *o, const float *win, int n) {
    int i,j; static const float g_twid9[18]={0.73727734f,0.79335334f,0.84339145f,0.88701083f,0.92387953f,0.95371695f,0.97629601f,0.99144486f,0.99904822f,0.67559021f,0.60876143f,0.53729961f,0.46174861f,0.38268343f,0.30070580f,0.21643961f,0.13052619f,0.04361938f};
    for (j=0;j<n;j++,grbuf+=18,o+=9){float co[9],si[9]; co[0]=-grbuf[0]; si[0]=grbuf[17]; for(i=0;i<4;i++){si[8-2*i]=grbuf[4*i+1]-grbuf[4*i+2];co[1+2*i]=grbuf[4*i+1]+grbuf[4*i+2];si[7-2*i]=grbuf[4*i+4]-grbuf[4*i+3];co[2+2*i]=-(grbuf[4*i+3]+grbuf[4*i+4]);} mp3L3_dct3_9(co); mp3L3_dct3_9(si); si[1]=-si[1];si[3]=-si[3];si[5]=-si[5];si[7]=-si[7]; i=0; for(;i<9;i++){float ovl=o[i],sum=co[i]*g_twid9[9+i]+si[i]*g_twid9[i]; o[i]=co[i]*g_twid9[i]-si[i]*g_twid9[9+i]; grbuf[i]=ovl*win[i]-sum*win[9+i]; grbuf[17-i]=ovl*win[9+i]+sum*win[i];}}
}

INLINE void mp3L3_idct3(float x0,float x1,float x2,float *dst){float m1=x1*0.86602540f,a1=x0-x2*0.5f;dst[1]=x0+x2;dst[0]=a1+m1;dst[2]=a1-m1;}
void imdct12(float *x,float *dst,float *overlap){ static const float g_twid3[6]={0.79335334f,0.92387953f,0.99144486f,0.60876143f,0.38268343f,0.13052619f}; float co[3],si[3]; mp3L3_idct3(-x[0],x[6]+x[3],x[12]+x[9],co); mp3L3_idct3(x[15],x[12]-x[9],x[6]-x[3],si); si[1]=-si[1]; for(int i=0;i<3;i++){float ovl=overlap[i],sum=co[i]*g_twid3[3+i]+si[i]*g_twid3[i];overlap[i]=co[i]*g_twid3[i]-si[i]*g_twid3[3+i];dst[i]=ovl*g_twid3[2-i]-sum*g_twid3[5-i];dst[5-i]=ovl*g_twid3[5-i]+sum*g_twid3[2-i];} }
static const float g_mdct_window[2][18]={{0.99904822f,0.99144486f,0.97629601f,0.95371695f,0.92387953f,0.88701083f,0.84339145f,0.79335334f,0.73727734f,0.04361938f,0.13052619f,0.21643961f,0.30070580f,0.38268343f,0.46174861f,0.53729961f,0.60876143f,0.67559021f},{1,1,1,1,1,1,0.99144486f,0.92387953f,0.79335334f,0,0,0,0,0,0,0.13052619f,0.38268343f,0.60876143f}};
int mp3L3_restore_reservoir(mp3dec *h, mp3_bs *bs, mp3dec_scratch *s, int main_data_begin) { int frame_bytes=(bs->limit-bs->pos)/8,bytes_have=vmin(h->reserv,main_data_begin); mcpy(s->maindata,h->reserv_buf+vmax(0,h->reserv-main_data_begin),vmin(h->reserv,main_data_begin)); mcpy(s->maindata+bytes_have,bs->buf+bs->pos/8,frame_bytes); s->bs.buf=s->maindata; s->bs.pos=0; s->bs.limit=(bytes_have+frame_bytes) * 8; return h->reserv>=main_data_begin; }
void mp3L3_decode(mp3dec *h, mp3dec_scratch *s, mp3L3_gr_info *gr_info, int nch){
    int ch,i,len; for(ch=0;ch<nch;ch++){int limit=s->bs.pos+gr_info[ch].part_23_length; mp3L3_decode_scalefactors(h->header,s->ist_pos[ch],&s->bs,gr_info+ch,s->scf,ch); mp3L3_huffman(s->grbuf[ch],&s->bs,gr_info+ch,s->scf,limit);} if ((h->header)[3] & 0x10/*is stereo*/) { mp3L3_intensity_stereo(s->grbuf[0],s->ist_pos[1],gr_info,h->header); } else if ((((h->header)[3]) & 0xE0) == 0x60 /*is stereo*/) { int j = 0; float *r = s->grbuf[0] + 576; for (;j<576;j++) { float a = s->grbuf[0][j], b = r[j]; s->grbuf[0][j] = a + b; r[j] = a - b; } }
    for(ch=0;ch<nch;ch++,gr_info++){
        int aa=31,n_long_bands=(gr_info->mixed_block_flag?2:0)<<(int)(((((h->header[2]) >> 2) & 3)+(((h->header[1]>>3)&1)+((h->header[1]>>4)&1))*3)==2); if(gr_info->n_short_sfb){aa=n_long_bands-1; float* gr=s->grbuf[ch]+n_long_bands*18; const u8* sfb=gr_info->sfbtab+gr_info->n_long_sfb; float *src=gr,*dst=s->syn[0]; for(;0!=(len=*sfb);sfb+=3,src+=2*len){for(i=0;i<len;i++,src++){*dst++=src[0*len];*dst++=src[1*len];*dst++=src[2*len];}} mcpy(gr,s->syn[0],(dst-s->syn[0])*sizeof(float));/*reorder*/}
        {static const float g_aa[2][8]={{.85749293f,.88174200f,.94962865f,.98331459f,.99551782f,.99916056f,.99989920f,.99999316f},{.51449576f,.47173197f,.31337745f,.18191320f,.09457419f,.04096558f,.01419856f,.00369997f}};float*abuf=s->grbuf[ch];for(;aa>0;aa--,abuf+=18){int k=0;for(;k<8;k++){float u=abuf[18+k],d=abuf[17-k];abuf[18+k]=u*g_aa[0][k]-d*g_aa[1][k];abuf[17-k]=u*g_aa[1][k]+d*g_aa[0][k];}}}
        {float*g_ptr=s->grbuf[ch],*o_ptr=h->mdct_overlap[ch];if(n_long_bands){mp3L3_imdct36(g_ptr,o_ptr,g_mdct_window[0],n_long_bands);g_ptr+=18*n_long_bands;o_ptr+=9*n_long_bands;}if(gr_info->block_type==2){int nbands=32-n_long_bands;for(;nbands>0;nbands--,o_ptr+=9,g_ptr+=18){float tmp[18];mcpy(tmp,g_ptr,sizeof(tmp));mcpy(g_ptr,o_ptr,6*sizeof(float));imdct12(tmp,g_ptr+6,o_ptr+6);imdct12(tmp+1,g_ptr+12,o_ptr+6);imdct12(tmp+2,o_ptr,o_ptr+6);}}else{mp3L3_imdct36(g_ptr,o_ptr,g_mdct_window[gr_info->block_type==3],32-n_long_bands);}} int b; float* grbuf=s->grbuf[ch]; for(b=0,grbuf+=18;b<32;b+=2,grbuf+=36)for(i=1;i<18;i+=2)grbuf[i]=-grbuf[i];/*change sign*/
    }
}
static __attribute__((noinline)) void mp3d_DCT_II(float *grbuf, int n){
    int i; for(int k=0;k<n;k++){
        float t[4][8],*x,*y=grbuf+k; for(x=t[0],i=0;i<8;i++,x++) { float x0=y[i*18], x1=y[(15-i)*18], x2=y[(16+i)*18],x3=y[(31-i)*18], t0=x0+x3, t1=x1+x2, t2=(x1-x2)*g_sec[3*i], t3=(x0-x3)*g_sec[3*i+1]; x[0]=t0+t1; x[8]=(t0-t1)*g_sec[3*i+2]; x[16]=t3+t2; x[24]=(t3-t2)*g_sec[3*i+2]; }
        for(x=t[0],i=0;i<4;i++,x+=8){float x0=x[0],x1=x[1],x2=x[2],x3=x[3],x4=x[4],x5=x[5],x6=x[6],x7=x[7],xt; xt=x0-x7; x0+=x7; x7=x1-x6; x1+=x6; x6=x2-x5; x2+=x5; x5=x3-x4; x3+=x4; x4=x0-x3; x0+=x3; x3=x1-x2; x1+=x2; x[0]=x0+x1; x[4]=(x0-x1)*.70710677f; x5+=x6; x6=(x6+x7)*.70710677f; x7+=xt; x3=(x3+x4)*.70710677f; x5-=x7*.198912367f; x7+=x5*.382683432f; x5-=x7*.198912367f; x0=xt-x6; xt+=x6; x[1]=(xt+x7)*.50979561f; x[2]=(x4+x3)*.54119611f; x[3]=(x0-x5)*.60134488f; x[5]=(x0+x5)*.89997619f; x[6]=(x4-x3)*1.30656302f; x[7]=(xt-x7)*2.56291556f;}
        for(i=0;i<7;i++,y+=4*18){y[0]=t[0][i];y[18]=t[2][i]+t[3][i]+t[3][i+1];y[36]=t[1][i]+t[1][i+1];y[54]=t[2][i+1]+t[3][i]+t[3][i+1];} y[0]=t[0][7];y[18]=t[2][7]+t[3][7];y[36]=t[1][7];y[54]=t[3][7];
    }
}
static __attribute__((noinline)) float mp3d_scale_pcm(float sample) { return sample*(1.f/32768.f); }
static __attribute__((noinline)) void mp3d_synth_pair(float *pcm, int nch, const float *z){ float a; a =(z[14*64]-z[0])*29; a+=(z[1*64]+z[13*64])*213; a+=(z[12*64]-z[2*64])*459; a+=(z[ 3*64]+z[11*64])*2037; a+=(z[10*64]-z[4*64])*5153; a+=(z[5*64]+z[9*64])*6574; a+=(z[8*64]-z[6*64])*37489; a+=z[7*64]*75038; pcm[0]=mp3d_scale_pcm(a); z+=2; a =z[14*64]*104; a+=z[12*64]*1567; a+=z[10*64]*9727; a+=z[8*64]*64019; a+=z[6*64]*-9975; a+=z[4*64]*-45; a+=z[2*64]*146; a+=z[0*64]*-5; pcm[16*nch]=mp3d_scale_pcm(a); }
static __attribute__((noinline)) void mp3d_synth(float *xl, float *dstl, int nch, float *lins) {
    int i; float *xr=xl+576*(nch-1), *dstr=dstl+(nch-1), *zlin=lins+15*64; const float *w=g_win; zlin[4*15]=xl[18*16];zlin[4*15+1]=xr[18*16];zlin[4*15+2]=xl[0];zlin[4*15+3]=xr[0]; zlin[4*31]=xl[1+18*16];zlin[4*31+1]=xr[1+18*16];zlin[4*31+2]=xl[1];zlin[4*31+3]=xr[1]; mp3d_synth_pair(dstr,nch,lins+4*15+1); mp3d_synth_pair(dstr+32*nch,nch,lins+4*15+64+1); mp3d_synth_pair(dstl,nch,lins+4*15); mp3d_synth_pair(dstl+32*nch,nch,lins+4*15+64);
    for(i=14;i>=0;i--){
        #define MP3_S0(k) {int j;float w0=*w++;float w1=*w++;float *vz=&zlin[4*i-k*64];float *vy=&zlin[4*i-(15-k)*64]; for(j=0;j<4;j++)b[j]=vz[j]*w1+vy[j]*w0,a[j]=vz[j]*w0-vy[j]*w1;}
        #define MP3_S1(k) {int j;float w0=*w++;float w1=*w++;float *vz=&zlin[4*i-k*64];float *vy=&zlin[4*i-(15-k)*64]; for(j=0;j<4;j++)b[j]+=vz[j]*w1+vy[j]*w0,a[j]+=vz[j]*w0-vy[j]*w1;}
        #define MP3_S2(k) {int j;float w0=*w++;float w1=*w++;float *vz=&zlin[4*i-k*64];float *vy=&zlin[4*i-(15-k)*64]; for(j=0;j<4;j++)b[j]+=vz[j]*w1+vy[j]*w0,a[j]+=vy[j]*w1-vz[j]*w0;}
        float a[4],b[4]; zlin[4*i]=xl[18*(31-i)]; zlin[4*i+1]=xr[18*(31-i)]; zlin[4*i+2]=xl[1+18*(31-i)]; zlin[4*i+3]=xr[1+18*(31-i)]; zlin[4*(i+16)]=xl[1+18*(1+i)];zlin[4*(i+16)+1]=xr[1+18*(1+i)];zlin[4*(i-16)+2]=xl[18*(1+i)];zlin[4*(i-16)+3]=xr[18*(1+i)]; MP3_S0(0) MP3_S2(1) MP3_S1(2) MP3_S2(3) MP3_S1(4) MP3_S2(5) MP3_S1(6) MP3_S2(7)
        dstr[(15-i)*nch]=mp3d_scale_pcm(a[1]); dstr[(17+i)*nch]=mp3d_scale_pcm(b[1]); dstl[(15-i)*nch]=mp3d_scale_pcm(a[0]); dstl[(17+i)*nch]=mp3d_scale_pcm(b[0]); dstr[(47-i)*nch]=mp3d_scale_pcm(a[3]); dstr[(49+i)*nch]=mp3d_scale_pcm(b[3]); dstl[(47-i)*nch]=mp3d_scale_pcm(a[2]); dstl[(49+i)*nch]=mp3d_scale_pcm(b[2]);
    }
}
static int mp3d_match_frame(const u8 *hdr, int mp3_bytes) { int i=0,nmatch; for(nmatch=0;nmatch<10;nmatch++){ i += mp3_hdr_frame_bytes(hdr+i)+((((hdr+i)[2]) & 0x2) ? (((((hdr+i)[1]) & 6) == 6) ? 4 : 1) : 0)/*header pad*/; if(i+4>mp3_bytes){return nmatch>0;} if(!mp3_hdr_compare(hdr,hdr+i)){return 0;} } return 1; }
static int mp3d_find_frame(const u8 *mp3, int mp3_bytes, int *ptr_frame_bytes) {
    int i;
    for(i=0;i<mp3_bytes-4;i++,mp3++){
        if (mp3[0] == 0xff && ((mp3[1] & 0xF0) == 0xf0 || (mp3[1] & 0xFE) == 0xe2) && (((mp3[1] >> 1) & 3) != 0) && ((mp3[2] >> 4) != 0) && ((mp3[2] >> 4) != 15) && ((((mp3[2] >> 2) & 3)) != 3)) { /*Valid mp3*/ int fb = mp3_hdr_frame_bytes(mp3),fp = fb + (((mp3[2]) & 0x2) ? ((((mp3[1]) & 6) == 6) ? 4 : 1) : 0)/*header pad*/; if ((fb && i + fp <= mp3_bytes&&mp3d_match_frame(mp3,mp3_bytes - i)) || (!i && fp == mp3_bytes)) { *ptr_frame_bytes=fp; return i; } }
    }
    *ptr_frame_bytes = 0;
    return mp3_bytes;
}
int mp3dec_decode_frame(mp3dec *dec, const u8 *mp3, int mp3_bytes, void *pcm, mp3dec_frame_info *info) {
    int i = 0, igr, frame_size = 0, success = 1;
    const u8 *hdr;
    mp3_bs bs_frame[1];
    if (mp3_bytes > 4 && dec->header[0] == 0xff && mp3_hdr_compare(dec->header,mp3)) { frame_size = mp3_hdr_frame_bytes(mp3) + (((mp3[2]) & 0x2) ? ((((mp3[1]) & 6) == 6) ? 4 : 1) : 0)/*header pad*/; if (frame_size != mp3_bytes && (frame_size + 4 > mp3_bytes || !mp3_hdr_compare(mp3,mp3 + frame_size))) frame_size = 0; }
    if (!frame_size) { mset(dec,0,sizeof(mp3dec)); i = mp3d_find_frame(mp3,mp3_bytes,&frame_size); if (!frame_size || i + frame_size > mp3_bytes) { info->frame_bytes = i; return 0; } }
    hdr = mp3 + i;
    mcpy(dec->header,hdr,4);
    info->frame_bytes = i + frame_size;
    info->channels = (((hdr[3]) & 0xC0) == 0xC0)/*is mono*/ ? 1 : 2 /*stereo*/;
    info->sample_rate = mp3_hdr_sample_rate_hz(hdr);
    info->layer = 4 - (((hdr[1]) >> 1) & 3);
    bs_frame[0].buf = hdr + 4;
    bs_frame[0].pos = 0;
    bs_frame[0].limit = (frame_size - 4) * 8;
    if ((!((hdr[1]) & 1))) { mp3_bs_get_bits(bs_frame,16); }
    if (info->layer != 3) return 0;  /* Layer 1/2 not supported */
    int main_data_begin = mp3L3_read_side_info(bs_frame,dec->scratch.gr_info,hdr); if (main_data_begin < 0 || bs_frame->pos > bs_frame->limit) { dec->header[0] = 0; return 0; }
    success = mp3L3_restore_reservoir(dec,bs_frame,&dec->scratch,main_data_begin);
    if (success && pcm != NULL) {
        for (igr=0;igr<(MP3_HDR_TEST_MPEG1(hdr)?2:1);igr++,pcm = (void*)((u8*)pcm + (sizeof(float) * 576 * info->channels))) {
            mset(dec->scratch.grbuf[0],0,576 * 2 * sizeof(float));
            mp3L3_decode(dec,&dec->scratch,dec->scratch.gr_info+igr*info->channels,info->channels);
            int ii, nch = info->channels,nbands = 18;
            for (ii=0;ii<nch;ii++) { mp3d_DCT_II(dec->scratch.grbuf[0] + 576*ii,nbands); }
            mcpy(dec->scratch.syn[0],dec->qmf_state,sizeof(float) * 15 * 64);
            for (ii=0;ii<nbands;ii+=2) { mp3d_synth(dec->scratch.grbuf[0] + ii,(float*)pcm + 32*nch*ii,nch,dec->scratch.syn[0] + ii*64);}
            mcpy(dec->qmf_state,dec->scratch.syn[0] + nbands*64,sizeof(float) * 15 * 64);
        }
    }
    int pos = (dec->scratch.bs.pos + 7) / 8u, remains = dec->scratch.bs.limit / 8u - pos;
    if (remains > 511) { pos += remains - 511; remains = 511; }
    if (remains >   0) { mmov(dec->reserv_buf,dec->scratch.maindata + pos,remains); }
    dec->reserv = remains;
    return success*mp3_hdr_frame_samples(dec->header);
}
static __attribute__((noinline)) size_t mp3_on_read(mp3 *p, void *buf, size_t n) { long result=OS_Read((FHandle)(uintptr_t)p->pUserData,buf,n); size_t r=(result > 0) ? (size_t)result : 0; p->streamCursor+=r; return r; }
static u8 mp3DataPool[4][1638400]; static bool mp3DataUsed[4];
static bool mp3_claim_data(mp3 *p){ for(int i=0;i<4;++i){ if(!mp3DataUsed[i]){ mp3DataUsed[i]=true; p->pData=mp3DataPool[i]; p->dataCapacity = 1638400; return true; } } return false; }
static void mp3_release_data(mp3 *p){ if(!p->pData){return;} for(int i=0;i<4;++i){ if(p->pData==mp3DataPool[i]){ mp3DataUsed[i]=false; break; } } p->pData=NULL; p->dataCapacity=0; }
static u32 mp3_decode_next_frame(mp3 *p, float *pPCMFrames) {
    u32 pcmFramesRead = 0; if(p->atEnd){return 0;}
    for (;;) {
        mp3dec_frame_info info; u64 rem=0; size_t n=0,bytesRead=0;
        if (p->dataSize < 16384) {if(!p->pData && !mp3_claim_data(p)){p->atEnd=1; return 0;} mmov(p->pData,p->pData+p->dataConsumed,p->dataSize); p->dataConsumed=0; rem=(p->streamLength>p->streamCursor) ? p->streamLength-p->streamCursor : 0; n=p->dataCapacity-p->dataSize; if(n>(size_t)rem) n=(size_t)rem; bytesRead=mp3_on_read(p,p->pData+p->dataSize,p->streamLength==U64_MAX ? p->dataCapacity-p->dataSize : n); if(!bytesRead && p->dataSize == 0){p->atEnd=1; return 0;} p->dataSize+=bytesRead;}
        if(p->dataSize > 2147483647) { p->atEnd = 1; return 0; } if(!p->pData){return 0;} pcmFramesRead = mp3dec_decode_frame(&p->decoder,p->pData+p->dataConsumed,(int)p->dataSize,pPCMFrames,&info); p->dataConsumed += (size_t)info.frame_bytes; p->dataSize -= (size_t)info.frame_bytes;
        if (pcmFramesRead > 0) { pcmFramesRead = mp3_hdr_frame_samples(p->decoder.header); p->pcmFConsInMP3F = 0; p->pcmFRemInMP3F = pcmFramesRead; p->mp3FChan = info.channels; p->mp3FrameSampleRate = info.sample_rate; break; }
        else if (info.frame_bytes == 0){mmov(p->pData,p->pData+p->dataConsumed,p->dataSize); p->dataConsumed=0; if(p->dataCapacity==p->dataSize){p->atEnd=1; return 0;} rem=(p->streamLength>p->streamCursor) ? p->streamLength-p->streamCursor : 0; n=p->dataCapacity-p->dataSize; if(n>(size_t)rem) n=(size_t)rem; bytesRead=mp3_on_read(p,p->pData+p->dataSize,p->streamLength==U64_MAX ? p->dataCapacity-p->dataSize : n); if(!bytesRead){p->atEnd=1; return 0;} p->dataSize+=bytesRead;}
    } return pcmFramesRead;
}
static void mp3_parse_lame_header(mp3 *p) {
    FHandle f=(FHandle)(uintptr_t)p->pUserData; u8 buf[4096]; long bytes_read = OS_Read(f,buf,sizeof(buf)); OS_Seek(f,(i64)p->streamStartOffset,0); if(bytes_read < 200){return;}
    for (long i=0;i<bytes_read-100;++i) {
        const u8 *h=buf+i; int bitrate_idx=((h[2]) >> 4);
        if (h[0]==0xff && ((h[1]&0xF0)==0xf0||(h[1]&0xFE)==0xe2) && ((((h[1]) >> 1) & 3)!=0) && (bitrate_idx!=0) && (bitrate_idx!=15) && ((((h[2]) >> 2) & 3)!=3)) {
            i32 is_mpeg1 = !!MP3_HDR_TEST_MPEG1((buf + i)), is_mono = ((((buf + i)[3]) & 0xC0) == 0xC0); i32 side_info_size = is_mpeg1 ? (is_mono ? 17 : 32) : (is_mono ? 9 : 17); i32 xing_offset = i + 4 + side_info_size;
            if (xing_offset + 8 < bytes_read) {
                if (mcmp(buf + xing_offset,"Xing",4) == 0 || mcmp(buf + xing_offset,"Info",4) == 0) {
                    u32 flags = ((u32)buf[xing_offset+4]<<24)|((u32)buf[xing_offset+5]<<16)|((u32)buf[xing_offset+6]<<8)|buf[xing_offset+7]; i32 lame_offset = xing_offset + 8;
                    if (flags & 0x1){u32 nfr=((u32)buf[lame_offset]<<24)|((u32)buf[lame_offset+1]<<16)|((u32)buf[lame_offset+2]<<8)|buf[lame_offset+3]; lame_offset+=4;/*frames*/ if(nfr && nfr<0x1000000){p->totalPCMFrameCount=(u64)(nfr+1)*mp3_hdr_frame_samples(h);}}
                    if (flags & 0x2){lame_offset+=4;/*bytes*/} if (flags & 0x4){lame_offset+=100;/*TOC*/} if (flags & 0x8){lame_offset+=4;/*quality*/}
                    if (lame_offset + 24 < bytes_read) { u8 *lame = buf + lame_offset; if (mcmp(lame,"LAME",4) == 0 || mcmp(lame,"Lavc",4) == 0) { u32 delay=(lame[21] << 4) | (lame[22] >> 4), padding=((lame[22] & 0xF) << 8) | lame[23]; u32 spf=mp3_hdr_frame_samples(h); p->delayInPCMFrames=delay + 528 + 1 + spf; p->paddingInPCMFrames=(padding > 529) ? padding - 529 : spf; } } return;
                }
            } return;
        }
    }
}
static bool mp3_init_internal(mp3 *p) {
    p->decoder.header[0]=0; p->streamCursor=p->streamStartOffset=0; p->streamLength=U64_MAX; p->delayInPCMFrames=p->paddingInPCMFrames=0; p->totalPCMFrameCount=U64_MAX;
    { i64 slen = OS_FileSize((FHandle)(uintptr_t)p->pUserData); if (slen > 0) { if(slen > 128){char tag[3]; OS_Seek((FHandle)(uintptr_t)p->pUserData,-128,2); if (mp3_on_read(p,tag,3) == 3 && tag[0]=='T' && tag[1]=='A' && tag[2]=='G') slen -= 128;} p->streamLength=(u64)slen; } OS_Seek((FHandle)(uintptr_t)p->pUserData,0,0); p->streamCursor=0; }
    { char h[10]; int rd=OS_Read((FHandle)(uintptr_t)p->pUserData,h,10); if(rd==10){ if(h[0]=='I'&&h[1]=='D'&&h[2]=='3'){u32 sz=(((u32)h[6] & 0x7F) << 21) | (((u32)h[7] & 0x7F) << 14) | (((u32)h[8] & 0x7F) << 7) | ((u32)h[9] & 0x7F); if(h[5] & 0x10) sz+=10; OS_Seek((FHandle)(uintptr_t)p->pUserData,(i32)sz,1); p->streamStartOffset+=10+sz; p->streamCursor=p->streamStartOffset;} else OS_Seek((FHandle)(uintptr_t)p->pUserData,0,0); } else OS_Seek((FHandle)(uintptr_t)p->pUserData,0,0); } mp3_parse_lame_header(p); u32 firstFramePCMFrameCount = mp3_decode_next_frame(p,(float*)p->pcmFrames); if(firstFramePCMFrameCount == 0){mp3_release_data(p); return false;} p->channels=p->mp3FChan; p->sampleRate=p->mp3FrameSampleRate; return true;
}
static bool mp3_init_file(mp3 *pMP3, const char *path) { if (!pMP3 || !path) return false; mset(pMP3,0,sizeof(mp3)); FHandle f = OS_OpenReadonly(path); if(f == INVALID_FHANDLE) return false; pMP3->pUserData = (void*)(uintptr_t)f; bool r = mp3_init_internal(pMP3); if (!r) { OS_Close(f); return false; } return true; }
static void mp3_uninit(mp3 *pMP3) { if (!pMP3) {return;} if (pMP3->pUserData) {OS_Close((FHandle)(uintptr_t)pMP3->pUserData); pMP3->pUserData=NULL;} mp3_release_data(pMP3); }
static void mp3_reset(mp3 *p) { p->pcmFConsInMP3F=0; p->pcmFRemInMP3F=0; p->currentPCMFrame=0; p->dataSize=0; p->atEnd=0; p->decoder.header[0]=0; }
static bool mp3_seek_to_start_of_stream(mp3 *p){u64 o=p->streamStartOffset;if(OS_Seek((FHandle)(uintptr_t)p->pUserData,o<=0x7FFFFFFF?(i32)o:0x7FFFFFFF,0) < 0) return 0; p->streamCursor = (o<=0x7FFFFFFF?(i32)o:0x7FFFFFFF); if(o>0x7FFFFFFF){o-=0x7FFFFFFF;while(o>0){i32 c=(o<=0x7FFFFFFF)?(i32)o:0x7FFFFFFF;if(OS_Seek((FHandle)(uintptr_t)p->pUserData,c,1) < 0) return 0; p->streamCursor += c; o-=c;}}mp3_reset(p);return 1;}
static u64 mp3_read_pcm_frames_raw(mp3 *p, u64 framesToRead, void *pBufferOut){
    u64 totalFramesRead=0;
    while(framesToRead>0){
        u32 framesToConsume; if(p->currentPCMFrame<p->delayInPCMFrames){ u32 skip=(u32)vmin(p->pcmFRemInMP3F,p->delayInPCMFrames-p->currentPCMFrame); p->currentPCMFrame+=skip; p->pcmFConsInMP3F+=skip; p->pcmFRemInMP3F-=skip; }
        framesToConsume=(u32)vmin(p->pcmFRemInMP3F,framesToRead);
        if(p->totalPCMFrameCount != U64_MAX && p->totalPCMFrameCount > p->paddingInPCMFrames){ if(p->currentPCMFrame<(p->totalPCMFrameCount-p->paddingInPCMFrames)){ u64 rem=(p->totalPCMFrameCount-p->paddingInPCMFrames)-p->currentPCMFrame; if(framesToConsume>rem) framesToConsume=(u32)rem; } else break; }
        if(pBufferOut){ float *out=(float*)((void*)((u8*)(pBufferOut)+(sizeof(float)*totalFramesRead*p->channels))); float *in =(float*)((void*)((u8*)(&p->pcmFrames[0])+(sizeof(float)*p->pcmFConsInMP3F*p->mp3FChan))); mcpy(out,in,sizeof(float)*framesToConsume*p->channels); }
        p->currentPCMFrame+=framesToConsume; p->pcmFConsInMP3F+=framesToConsume; p->pcmFRemInMP3F-=framesToConsume; totalFramesRead+=framesToConsume; framesToRead-=framesToConsume;
        if(framesToRead==0){break;} if(p->totalPCMFrameCount!=U64_MAX && p->totalPCMFrameCount>p->paddingInPCMFrames && p->currentPCMFrame>=(p->totalPCMFrameCount-p->paddingInPCMFrames)) break; if(mp3_decode_next_frame(p,(float*)p->pcmFrames)==0) break;
    } return totalFramesRead;
}
static u64 mp3_read_pcm_frames_f32(mp3* m, u64 framesToRead, float *pBufferOut){ if(!m) {return 0;} return mp3_read_pcm_frames_raw(m,framesToRead,pBufferOut); }
static bool mp3_seek_to_pcm_frame(mp3* m, u64 fidx){ if(!m) {return 0;} if(fidx==0){return mp3_seek_to_start_of_stream(m);} if(fidx<m->currentPCMFrame){ if(!mp3_seek_to_start_of_stream(m)) {return 0;} } u64 toSkip=fidx-m->currentPCMFrame; u64 skipped=mp3_read_pcm_frames_f32(m,toSkip,NULL); return skipped==toSkip; }
static u64 mp3_get_pcm_frame_count(mp3* pMP3){
    u64 total; if(pMP3->totalPCMFrameCount!=U64_MAX){ total=pMP3->totalPCMFrameCount; if(total>=pMP3->delayInPCMFrames){total-=pMP3->delayInPCMFrames;} if(total>=pMP3->paddingInPCMFrames){total-=pMP3->paddingInPCMFrames;} return total; }
    u64 savedFrame=pMP3->currentPCMFrame; if(!mp3_seek_to_start_of_stream(pMP3)) return 0; total=0; for(;;){ u32 n=mp3_decode_next_frame(pMP3,NULL); if(!n){break;}total+=n; }
    pMP3->totalPCMFrameCount = total; mp3_seek_to_start_of_stream(pMP3); mp3_seek_to_pcm_frame(pMP3,savedFrame); if(total>=pMP3->delayInPCMFrames){total-=pMP3->delayInPCMFrames;} if(total>=pMP3->paddingInPCMFrames){total-=pMP3->paddingInPCMFrames;} return total;
}
typedef struct { FHandle fp; u16 channels,bitsPerSample; u32 sampleRate; u64 totalPCMFrameCount,bytesRemaining; } Wav;
static bool WavInit(Wav *w, const char *path) {
    u8 buf[36]; mset(w,0,sizeof(*w)); w->fp = OS_OpenReadonly(path); if (w->fp == INVALID_FHANDLE) return false; if (OS_Read(w->fp,buf,12) != 12) goto fail; if (mcmp(buf,"RIFF",4) != 0) goto fail; if (mcmp(buf+8,"WAVE",4) != 0) goto fail; bool got_fmt = false, got_data = false;
    for (;;) {
        u8 chunkId[4],szBuf[4]; if ((OS_Read(w->fp,chunkId,4) != 4) || (OS_Read(w->fp,szBuf,4) != 4)) break; u32 chunkSize = (u32)(szBuf[0]|(szBuf[1]<<8)|(szBuf[2]<<16)|(szBuf[3]<<24));
        if (mcmp(chunkId,"fmt ",4) == 0) {
            if(chunkSize < 16){goto fail;} u8 fmt[18]; u32 toRead=chunkSize < 18 ? chunkSize : 18; if(OS_Read(w->fp,fmt,toRead) != (long)toRead)goto fail; u16 fmtTag=(u16)((fmt+0)[0]|((fmt+0)[1]<<8)); w->channels=(u16)((fmt+2)[0]|((fmt+2)[1]<<8)); w->sampleRate=(u32)((fmt+4)[0]|((fmt+4)[1]<<8)|((fmt+4)[2]<<16)|((fmt+4)[3]<<24)); w->bitsPerSample=(u16)((fmt+14)[0]|((fmt+14)[1]<<8));
            if (fmtTag == 0xFFFE && toRead >= 18) { u16 cbSize=(u16)((fmt+16)[0]|((fmt+16)[1]<<8)); u32 consumed=toRead; if (cbSize >= 22) { u8 ext[22]; if(OS_Read(w->fp,ext,22) == 22){fmtTag=(u16)((ext+6)[0]|((ext+6)[1]<<8)); consumed += 22;} } if (chunkSize > consumed)OS_Seek(w->fp,(i64)(chunkSize-consumed),1); } else if (chunkSize > toRead)OS_Seek(w->fp,(i64)(chunkSize-toRead),1);
            if (fmtTag != 0x1) goto fail;/*PCM format*/ if ((w->bitsPerSample != 8 && w->bitsPerSample != 16) || w->sampleRate == 0) goto fail; got_fmt=true;
        } else if(mcmp(chunkId,"data",4) == 0){u32 bpf=(u32)w->channels*(w->bitsPerSample/8); if(bpf == 0)goto fail; w->bytesRemaining=chunkSize-(chunkSize%bpf); w->totalPCMFrameCount=w->bytesRemaining/bpf; got_data=true; break;}
        else OS_Seek(w->fp,(i64)(chunkSize + (chunkSize & 1)),1);
    } if (got_fmt && got_data){return true;} fail: if(w->fp != INVALID_FHANDLE){OS_Close(w->fp); w->fp=INVALID_FHANDLE;} return false;
}

static u64 WavReadPCMFrames(Wav *w, u64 ftr/*Frames to read*/, float *out) {
    if(!w || !out || ftr == 0){return 0;} u32 bps = w->bitsPerSample; u32 bpf = (u32)w->channels * (bps / 8); if(bpf == 0){return 0;} u64 framesLeft=w->bytesRemaining / bpf; if(ftr > framesLeft){ftr=framesLeft;} u64 totalRead=0; u8  tmp[4096];
    while (ftr > 0) { u64 bf=ftr; u64 bb=bf*bpf; if(bb > sizeof(tmp)){bf=sizeof(tmp)/bpf; bb=bf*bpf; } long g=OS_Read(w->fp,tmp,(size_t)bb); if(g<=0){break;} u64 got=(u64)g/bpf; if(!got){break;} u64 samples=got*w->channels; if(bps == 8){for (u64 i=0;i<samples;++i){*out++=(tmp[i]/255.0f)*2.0f-1.0f;}}else{for(u64 i=0;i<samples;++i){i16 s; mcpy(&s,tmp+i*2,2); *out++=s*(1.0f/32768.0f);}}/*16bit LE*/ w->bytesRemaining-=got*bpf; ftr-=got; totalRead+=got; if(got<bf)break;} return totalRead;
}
#define MP3_RESAMPLE_FIFO_FRAMES 2048u
typedef struct { u32 src_rate,channels; u64 phase,phase_step,decoded_frames,fifo_first; u32 phase_remainder,phase_remainder_step,fifo_count,fifo_head; bool eof; float fifo[MP3_RESAMPLE_FIFO_FRAMES*2]; } mp3_resampler_t;
static void mp3_resampler_init(mp3_resampler_t *r, mp3 *dec) {
    mset(r,0,sizeof(*r)); r->src_rate=vclamp(dec->sampleRate ? dec->sampleRate : AUDIO_RATE,8000u,96000u); r->channels=dec->channels ? dec->channels : 2; if(r->channels>2){r->channels=2;}
    u64 numerator=(u64)r->src_rate<<32; r->phase_step=numerator/AUDIO_RATE; r->phase_remainder_step=(u32)(numerator%AUDIO_RATE);
}
static void mp3_resampler_trim(mp3_resampler_t *r, u64 keep_from) {
    while(r->fifo_count && r->fifo_first<keep_from){r->fifo_head=(r->fifo_head+1u)%MP3_RESAMPLE_FIFO_FRAMES; r->fifo_count--; r->fifo_first++;}
}
static void mp3_resampler_fill(mp3_resampler_t *r, mp3 *dec, u64 needed_end) {
    float decoded[MP3_RESAMPLE_FIFO_FRAMES*2];
    while(!r->eof && r->decoded_frames<needed_end){
        u32 room=MP3_RESAMPLE_FIFO_FRAMES-r->fifo_count; if(!room){break;} u64 want=needed_end-r->decoded_frames; if(want>room){want=room;}
        u64 got=mp3_read_pcm_frames_f32(dec,want,decoded); if(!got){r->eof=true;break;} u32 channels=r->channels;
        for(u64 i=0;i<got;i++){u32 dst=(r->fifo_head+r->fifo_count+i)%MP3_RESAMPLE_FIFO_FRAMES; float l=decoded[i*channels]; float rr=(channels>1)?decoded[i*channels+1]:l; r->fifo[dst*2]=l; r->fifo[dst*2+1]=rr;}
        r->fifo_count+=(u32)got; r->decoded_frames+=got; if(got<want){r->eof=true;break;}
    }
}
static bool mp3_resampler_sample(mp3_resampler_t *r, u64 index, u32 channel, float *sample) {
    if(index<r->fifo_first){return false;} u64 relative=index-r->fifo_first; if(relative>=r->fifo_count){return false;} u32 slot=(r->fifo_head+(u32)relative)%MP3_RESAMPLE_FIFO_FRAMES; *sample=r->fifo[slot*2+channel]; return true;
}
static bool mp3_resampler_period(mp3 *dec, mp3_resampler_t *r, i32 frames, float *out) {
    bool produced=false;
    for(i32 f=0;f<frames;f++){
        u64 index=r->phase>>32; mp3_resampler_trim(r,index); mp3_resampler_fill(r,dec,index+2);
        float l0=0.0f,l1=0.0f,r0=0.0f,r1=0.0f; bool have_l=mp3_resampler_sample(r,index,0,&l0),have_r=mp3_resampler_sample(r,index,1,&r0); bool have_l1=mp3_resampler_sample(r,index+1,0,&l1),have_r1=mp3_resampler_sample(r,index+1,1,&r1);
        float fraction=(float)(r->phase&0xffffffffull)*(1.0f/4294967296.0f); float l=have_l?l0:0.0f,rr=have_r?r0:0.0f; if(have_l&&have_l1){l=l0+fraction*(l1-l0);} if(have_r&&have_r1){rr=r0+fraction*(r1-r0);} out[f*2]=l; out[f*2+1]=rr; produced|=have_l;
        r->phase+=r->phase_step; r->phase_remainder+=r->phase_remainder_step; if(r->phase_remainder>=AUDIO_RATE){r->phase++; r->phase_remainder-=AUDIO_RATE;}
    }
    mp3_resampler_trim(r,r->phase>>32); return produced;
}
typedef struct mp3_channel_s { mp3 dec; mp3_resampler_t resampler; bool open; u32 src_rate; u64 frames_decoded; u64 total_frames; float fade_vol,fade_target,fade_step; } mp3_channel_t; typedef struct log_channel_s { mp3 dec; mp3_resampler_t resampler; u32 src_rate; } log_channel_t;
typedef struct { float *samples; u32 frame_count; float frame_pos; float volume; float pitch; bool looping,positional; bool playing; V3 pos; size_t allocSize; i32 cacheSlot; float pan,lpL,lpR; } wav_channel_t;
static wav_channel_t wav_ch[MAX_CHANNELS],*ext_ch[MAX_CHANNELS]; static u32 wav_count,ext_count; static u32 mp3_slot; static log_channel_t* log_ch; static const char* videoPageClip = NULL;
static mp3_channel_t* mp3_ch[2]; static bool mp3_paused; static float mp3_remaining[2]; static mp3_channel_t* mp3_fade_out_target[2]; static i32 mp3_fade_out_ms[2];
static void resample_stereo_inplace(float* buf,size_t nativeBytes,u32* frames,u32 src_rate,size_t* sz) {
    if (!src_rate) src_rate=AUDIO_RATE; if (src_rate==AUDIO_RATE) { if (sz) *sz=nativeBytes; return; }
    u32 sf=*frames,df=(u32)((u64)sf*AUDIO_RATE/src_rate); float ratio=(float)sf/(float)df; i64 step=df>sf ? -1 : 1,end=df>sf ? -1 : (i64)df;
    for (i64 i=df>sf ? (i64)df-1 : 0;i!=end;i+=step) { float pos=i*ratio; u32 a=(u32)pos,b=a+1<sf ? a+1 : a; float t=pos-a;
        float l0=buf[a*2],l1=buf[b*2],r0=buf[a*2+1],r1=buf[b*2+1]; buf[i*2]=l0+t*(l1-l0); buf[i*2+1]=r0+t*(r1-r0);
    } if (sz) *sz=(size_t)df*2*sizeof(float); *frames=df;
}
static void WavUnInit(Wav *w) { if (w->fp != INVALID_FHANDLE) { OS_Close(w->fp); w->fp = INVALID_FHANDLE; } }
typedef struct { char path[128]; u64 pathHash; u32 pathLen; float* samples; size_t allocSize; size_t poolOfs; u32 frame_count; u32 refs; u64 lastUse; float lastPlayTime; bool used; } AudioCacheEntry;    typedef struct { size_t ofs,size; bool used; } ACacheSpan;
static AudioCacheEntry g_acache[512]; static ACacheSpan g_acacheSpans[1025]; static i32 g_acacheIdx[1024],g_acacheSpanCount; static size_t g_acacheBytes;
static void acachePoolInit() { if (g_acacheSpanCount) { return; } g_acacheSpans[0].ofs = 0; g_acacheSpans[0].size = 16777216; g_acacheSpans[0].used = false; g_acacheSpanCount = 1; }
static size_t acachePoolAlloc(size_t bytes) { acachePoolInit(); bytes = (bytes + 7u) & ~(size_t)7u; for (i32 i = 0; i < g_acacheSpanCount; i++) { if (g_acacheSpans[i].used || g_acacheSpans[i].size < bytes) { continue; } size_t ofs = g_acacheSpans[i].ofs; size_t rem = g_acacheSpans[i].size - bytes; if (rem >= 64u && g_acacheSpanCount < 1025) { for (i32 j = g_acacheSpanCount; j > i + 1; j--) { g_acacheSpans[j] = g_acacheSpans[j-1]; } g_acacheSpans[i+1].ofs = ofs + bytes; g_acacheSpans[i+1].size = rem; g_acacheSpans[i+1].used = false; g_acacheSpanCount++; g_acacheSpans[i].size = bytes; } g_acacheSpans[i].used = true; return ofs; } return (size_t)-1; }
static void acachePoolFree(size_t ofs) { for (i32 i = 0; i < g_acacheSpanCount; i++) { if (!g_acacheSpans[i].used || g_acacheSpans[i].ofs != ofs) { continue; } g_acacheSpans[i].used = false; if (i + 1 < g_acacheSpanCount && !g_acacheSpans[i+1].used) { g_acacheSpans[i].size += g_acacheSpans[i+1].size; for (i32 j = i + 1; j + 1 < g_acacheSpanCount; j++) { g_acacheSpans[j] = g_acacheSpans[j+1]; } g_acacheSpanCount--; } if (i > 0 && !g_acacheSpans[i-1].used) { g_acacheSpans[i-1].size += g_acacheSpans[i].size; for (i32 j = i; j + 1 < g_acacheSpanCount; j++) { g_acacheSpans[j] = g_acacheSpans[j+1]; } g_acacheSpanCount--; } return; } }
static u64 audioPathHash(const char* p) { u64 h = 1469598103934665603ull; for (; *p; ++p) { h ^= (u8)*p; h *= 1099511628211ull; } return h; }
static void audioCacheInit() { static bool g_acacheReady = false; if (g_acacheReady) { return; } g_acacheReady = true; for (u32 i = 0; i < 1024; i++) { g_acacheIdx[i] = -1; } }
static void audioCacheIndexRebuild() { for (u32 i = 0; i < 1024; i++) { g_acacheIdx[i] = -1; } for (u32 i = 0; i < 512; i++) { if (!g_acache[i].used) { continue; } u32 slot = (u32)(g_acache[i].pathHash % 1024); while (g_acacheIdx[slot] >= 0) { slot = (slot + 1) % 1024; } g_acacheIdx[slot] = (i32)i; } }
static i32 audioCacheFind(const char* path) { audioCacheInit(); u64 h = audioPathHash(path); u32 len = (u32)slen(path); u32 slot = (u32)(h % 1024); for (u32 i = 0; i < 1024; i++) { i32 e = g_acacheIdx[(slot + i) % 1024]; if (e < 0) { return -1; } if (g_acache[e].pathHash != h || g_acache[e].pathLen != len) { continue; } if (len < sizeof(g_acache[e].path) && !sEqual(g_acache[e].path, path)) { continue; } return e; } return -1; }
static void audioCacheDrop(i32 e) { if (e < 0 || !g_acache[e].used) { return; } if (g_acache[e].samples) { acachePoolFree(g_acache[e].poolOfs); } g_acacheBytes -= g_acache[e].allocSize; g_acache[e].used = false; g_acache[e].samples = NULL; g_acache[e].allocSize = 0; g_acache[e].refs = 0; g_acache[e].path[0] = 0; g_acache[e].pathHash = 0; g_acache[e].pathLen = 0; }
static bool audioCacheEvictOne() { u64 oldest = ~0ull; i32 victim = -1; for (u32 i=0;i<512;++i) { if (g_acache[i].used && g_acache[i].refs == 0 && g_acache[i].lastUse < oldest) { oldest = g_acache[i].lastUse; victim = (i32)i; } } if (victim < 0) { return false; } audioCacheDrop(victim); audioCacheIndexRebuild(); return true; }
static i32 audioCacheAcquire(const char* path, bool isMp3, float** outSamples, u32* outFrames, size_t* outSize) {
    *outSamples = NULL; *outFrames = 0; *outSize = 0; static u64 acacheClock = 0;
    i32 e = audioCacheFind(path); if (e >= 0) { g_acache[e].refs++; g_acache[e].lastUse = ++acacheClock; g_acache[e].lastPlayTime = World.pauseRelativeTime; *outSamples = g_acache[e].samples; *outFrames = g_acache[e].frame_count; *outSize = g_acache[e].allocSize; return e; }
    union { mp3 m; Wav w; } src; u64 nf; u32 rate,channels;
    if (isMp3) { if (!mp3_init_file(&src.m,path)) return -1; rate=src.m.sampleRate; channels=src.m.channels; nf=mp3_get_pcm_frame_count(&src.m); if (!nf) goto fail; } else { if (!WavInit(&src.w,path)) return -1; rate=src.w.sampleRate; channels=src.w.channels; if (channels>2) goto fail; nf=src.w.totalPCMFrameCount; }
    u64 df = rate && rate != AUDIO_RATE ? nf * AUDIO_RATE / rate : nf; size_t nativeBytes = (size_t)nf * AUDIO_CHANNELS * sizeof(float), blockBytes = (nf > df ? nf : df) * AUDIO_CHANNELS * sizeof(float); if (blockBytes > 16777216) { DualLogError("Sound %s decodes past the audio cache pool (%zu bytes)\n",path,blockBytes); goto fail; }
    audioCacheInit(); i32 slot = -1;
    for (u32 i = 0; i < 512; i++) { if (!g_acache[i].used) { slot = (i32)i; break; } }
    while (slot < 0) { if (!audioCacheEvictOne()) goto fail; for (u32 i = 0; i < 512; i++) { if (!g_acache[i].used) { slot = (i32)i; break; } } }
    size_t ofs = acachePoolAlloc(blockBytes); while (ofs == (size_t)-1) { if (!audioCacheEvictOne()) goto fail; ofs = acachePoolAlloc(blockBytes); }
    static float acachePool[4194304];
    float* buf = (float*)((u8*)acachePool + ofs);
    if (isMp3) mp3_seek_to_pcm_frame(&src.m,0);
    u64 got=isMp3 ? mp3_read_pcm_frames_f32(&src.m,nf,buf) : WavReadPCMFrames(&src.w,nf,buf);
    if (isMp3 && !got) { acachePoolFree(ofs); goto fail; }
    if (channels==1) for (i64 i=(i64)got-1;i>=0;--i) { buf[i*2+1]=buf[i]; buf[i*2]=buf[i]; }
    if (isMp3) mp3_uninit(&src.m); else WavUnInit(&src.w);
    u32 frames=(u32)got; size_t sz; resample_stereo_inplace(buf,nativeBytes,&frames,rate,&sz);
    g_acache[slot].used = true; g_acache[slot].samples = buf; g_acache[slot].poolOfs = ofs; g_acache[slot].allocSize = blockBytes; g_acache[slot].frame_count = frames; g_acache[slot].refs = 1; g_acache[slot].lastUse = ++acacheClock; g_acache[slot].lastPlayTime = World.pauseRelativeTime;
    g_acache[slot].pathHash = audioPathHash(path); g_acache[slot].pathLen = (u32)slen(path);
    u32 plen = slen(path); if (plen >= sizeof(g_acache[slot].path)) plen = sizeof(g_acache[slot].path) - 1; mcpy(g_acache[slot].path, path, plen); g_acache[slot].path[plen] = 0;
    g_acacheBytes += blockBytes;
    audioCacheIndexRebuild();
    *outSamples = buf; *outFrames = frames; *outSize = sz;
    return slot;
    fail: if (isMp3) mp3_uninit(&src.m); else WavUnInit(&src.w); return -1;
}
static void audioCacheRelease(i32 slot) { if (slot < 0 || slot >= 512 || !g_acache[slot].used) { return; } if (g_acache[slot].refs) { g_acache[slot].refs--; } }
static void audioCachePrune() { float now = World.pauseRelativeTime; bool dropped = false; for (u32 i = 0; i < 512; i++) { if (!g_acache[i].used || g_acache[i].refs) { continue; } if ((now - g_acache[i].lastPlayTime) < 30.0f) { continue; } audioCacheDrop((i32)i); dropped=true; } if (dropped) audioCacheIndexRebuild(); }
static void WavReleaseSamples(wav_channel_t* w) { if (!w->samples) { return; } if (w->cacheSlot >= 0) { audioCacheRelease(w->cacheSlot); w->cacheSlot = -1; } w->samples = NULL; w->allocSize = 0; } /*samples always live in the static cache pool now; nothing to free*/
i32 GetFreeWavSlot(){i32 retval=-1; for (u32 i=0;i<wav_count;++i){if(!wav_ch[i].playing){if(wav_ch[i].samples){WavReleaseSamples(&wav_ch[i]);} retval=i; break;}} if (retval < 0 && wav_count < MAX_CHANNELS) { retval = (i32)wav_count; wav_count++; } return retval;}
// Audio Synthesis Engine
typedef struct SynthVoice SynthVoice;
typedef float (*SynthFn)(SynthVoice*);
typedef struct SynthVoice { SynthFn fn; u32 frame,frames; float vol,pitch; V3 pos; bool positional,active; float p[4],s[8]; } SynthVoice;
static float rev_buf[4][REV_BUF_LEN]/*4 comb delay lines, ~1.7MB static*/, ap_buf[2][3533]; /*2 allpass lines, prime lengths*/ static u32 rev_idx[4], ap_idx[2], rev_len[4]; /*per-comb delay length in samples*/ static float rev_fb[4]/*per-comb feedback gain*/, rev_lp[4]/*per-comb LP filter state (damps high freqs in tail)*/, rev_wet = 0.20f, rev_wetTarget = 0.20f, rev_dry = 1.00f; static SynthVoice syn_ch[MAX_SYNTH_VOICES]; static const u32 REV_BASE[4]={1373,1607,1931,2269};
static const u32 AP_LEN[2]={379,547}; /*Allpass delay lengths — fixed, short for diffusion not coloration.*/
static const struct {float sz,wet;} ReverbPresetParams[28]={{0.0f,0.0f}/*0:Off*/,{0.3f,0.4f}/*1:Generic*/,{0.1f,0.3f}/*2:PaddedCell*/,{0.4f,0.5f}/*3:Room*/,{0.6f,0.7f}/*4:Bathroom*/,{0.5f,0.6f}/*5:Livingroom*/,{0.8f,0.7f}/*6:Stoneroom*/,{0.9f,0.8f}/*7:Auditorium*/,{1.0f,0.9f}/*8:ConcertHall*/,{0.95f,0.85f}/*9:Cave*/,{1.0f,0.8f}/*10:Arena*/,{0.9f,0.75f}/*11:Hangar*/,{0.2f,0.4f}/*12:CarpetHallway*/,{0.4f,0.5f}/*13:Hallway*/,{0.7f,0.65f}/*14:StoneCorridor*/,
                                                            {0.5f,0.55f}/*15:Alley*/,{0.4f,0.4f}/*16:Forest*/,{0.6f,0.5f}/*17:City*/,{0.8f,0.6f}/*18:Mountains*/,{0.85f,0.7f}/*19:Quarry*/,{0.2f,0.3f}/*20:Plain*/,{0.5f,0.45f}/*21:ParkingLot*/,{0.9f,0.8f}/*22:SewerPipe*/,{0.7f,0.9f}/*23:Underwater*/,{0.3f,0.6f}/*24:Drugged*/,{0.4f,0.7f}/*25:Dizzy*/,{0.9f,0.95f}/*26:Psychotic*/,{0.5f,0.5f}/*27:Default*/};
void synth_set_room(float sz, float wet) {
    static float last = -1.0f; if (sz != last) { float scale = 1.0f + sz*4.0f, fb = 0.3f + sz*0.62f; for (u32 i=0;i<4;++i) { u32 len = (u32)(REV_BASE[i] * scale); if (len >= REV_BUF_LEN) len = REV_BUF_LEN - 1; rev_len[i] = len; rev_fb[i] = fb * (0.97f + i*0.007f); } last = sz; } rev_wetTarget = wet; rev_dry = 1.0f;
}
void synth_set_reverb_preset(u16 preset) { if (preset < 28) { synth_set_room(ReverbPresetParams[preset].sz,ReverbPresetParams[preset].wet); } else { synth_set_room(0.5f,0.5f); } }
static float reverb_tick(float in){float s=0.0f; for(u32 i=0;i<4;++i){float delayed=rev_buf[i][rev_idx[i]]; rev_lp[i]+=0.5f*(delayed-rev_lp[i]); rev_buf[i][rev_idx[i]]=in+rev_lp[i]*rev_fb[i]; rev_idx[i]=(rev_idx[i]+1>=rev_len[i]) ? 0 : rev_idx[i]+1; s+=delayed;} s*=0.25f; for(u32 i=0;i<2;++i){float delayed=ap_buf[i][ap_idx[i]]; float w=s+delayed*0.5f; ap_buf[i][ap_idx[i]]=w; ap_idx[i]=(ap_idx[i]+1>=AP_LEN[i]) ? 0 : ap_idx[i]+1; s=delayed-0.5f*w;} return s;}
static V3 audHead, audRight;
static void AudioRefreshBasis() { audHead = World.position[PLAYER1]; audRight = World.instances[PLAYER1].right; if (V3_dot(audRight, audRight) < 0.001f) audRight = quat_rot_v3(World.rotation[PLAYER1], (V3){1.0f, 0.0f, 0.0f}); }
static void AudioPanGains(float pan, float* gL, float* gR) { *gL = 1.0f - (pan > 0.0f ? pan : 0.0f); *gR = 1.0f - (pan < 0.0f ? -pan : 0.0f); }
static float AudioAzimuthPan(V3 head, V3 right, V3 pos) { V3 to = V3_AsubB(pos, head); float dist = V3_Mag(to); if (dist < 0.001f) return 0.0f; return vclamp(V3_dot(to, right) / dist, -1.0f, 1.0f); }
static u32 AudioEdgeCrossed(i32 x, i32 z, i32 nx, i32 nz) {
    u32 cs = gridCellStates[(z * WORLDX) + x];
    if (nz == z) { u32 cf = (nx > x) ? CELL_CLOSEDEAST : CELL_CLOSEDWEST, nf = (nx > x) ? CELL_CLOSEDWEST : CELL_CLOSEDEAST; return ((cs & cf) || (gridCellStates[(nz * WORLDX) + nx] & nf)) ? 1u : 0u; }
    if (nx == x) { u32 cf = (nz > z) ? CELL_CLOSEDNORTH : CELL_CLOSEDSOUTH, nf = (nz > z) ? CELL_CLOSEDSOUTH : CELL_CLOSEDNORTH; return ((cs & cf) || (gridCellStates[(nz * WORLDX) + nx] & nf)) ? 1u : 0u; }
    i32 dx = (nx > x) ? 1 : -1, dz = (nz > z) ? 1 : -1;
    u32 cf_ew = (dx > 0) ? CELL_CLOSEDEAST : CELL_CLOSEDWEST, cf_ns = (dz > 0) ? CELL_CLOSEDNORTH : CELL_CLOSEDSOUTH;
    bool c_ew = (cs & cf_ew) != 0, c_ns = (cs & cf_ns) != 0, n_ew = false, n_ns = false;
    u32 nsN = gridCellStates[(z + dz) * WORLDX + x]; n_ew = (nsN & cf_ew) != 0 && (nsN & CELL_OPEN);
    u32 ewN = gridCellStates[z * WORLDX + x + dx]; n_ns = (ewN & cf_ns) != 0 && (ewN & CELL_OPEN);
    return ((c_ns || n_ew) && (c_ew || n_ns)) ? 1u : 0u;
}
static u32 AudioWallCrossings(u16 px, u16 pz, u16 sx, u16 sz) {
    i32 x0 = px, z0 = pz, x1 = sx, z1 = sz;
    i32 dx = x1 - x0, dz = z1 - z0;
    i32 ax = vabs(dx), az = vabs(dz);
    i32 sx2 = (dx > 0) ? 1 : -1, sz2 = (dz > 0) ? 1 : -1;
    u32 crossings = 0;
    i32 x = x0, z = z0;
    if (ax >= az) { i32 err = 2 * az - ax; for (i32 i = 0; i < ax; ++i) { i32 nx = x + sx2, nz = z; if (err >= 0) { nz = z + sz2; err -= 2 * ax; } err += 2 * az; crossings += AudioEdgeCrossed(x, z, nx, nz); x = nx; z = nz; } }
    else { i32 err = 2 * ax - az; for (i32 i = 0; i < az; ++i) { i32 nx = x, nz = z + sz2; if (err >= 0) { nx = x + sx2; err -= 2 * az; } err += 2 * ax; crossings += AudioEdgeCrossed(x, z, nx, nz); x = nx; z = nz; } }
    return crossings;
}
static float AudioOcclusion(u16 px, u16 pz, u16 sx, u16 sz) { float occ = 1.0f; u32 walls = AudioWallCrossings(px, pz, sx, sz); for (u32 i = 0; i < walls; ++i) occ *= 0.5f; if (occ < 0.0625f) occ = 0.0625f; return occ; }
static float early_buf[16384]; static u32 early_idx, early_d1, early_d2, early_d3; static float early_level, early_wet; static V3 early_wallDir;
void synth_set_early(u16 delaySamp, V3 wallDir, float level) { early_d1 = delaySamp; early_d2 = early_d1 * 2u; if (early_d2 > 8192u) early_d2 = 8192u; early_d3 = 716; early_wallDir = wallDir; early_level = level; }
static void synth_mix(SynthVoice* v, float* mix, i32 frames) { float vol=AppliedFXVol(v->vol); float volL=vol, volR=vol; if(v->positional){float d=V3_Dist(v->pos,audHead); vol*=(d >= 64.0f) ? 0.0f : (d <= 1.0f) ? 1.0f : 1.0f-(d-1.0f)/63.0f; float gL,gR; AudioPanGains(AudioAzimuthPan(audHead,audRight,v->pos),&gL,&gR); u16 pc=PosGetCellCoords(audHead.x,audHead.z), sc=PosGetCellCoords(v->pos.x,v->pos.z); float occ=AudioOcclusion((u16)(pc % WORLDX),(u16)(pc / WORLDX),(u16)(sc % WORLDX),(u16)(sc / WORLDX)); volL=vol*occ*gL; volR=vol*occ*gR;} for(i32 f=0;f<frames;f++){if(v->frame >= v->frames){v->active=false; return;} float s=v->fn(v); mix[f*2+0]+=s*volL; mix[f*2+1]+=s*volR; v->frame++;} }
void synth_reverb_apply(float* mix, i32 frames){ rev_wet += (rev_wetTarget - rev_wet) * 0.1f; early_wet += (early_level - early_wet) * 0.1f; if (rev_wet < 0.001f && early_wet < 0.001f) return; float wallPan = vclamp(V3_dot(early_wallDir, audRight), -1.0f, 1.0f); float eL1, eR1, eL2, eR2; AudioPanGains(wallPan, &eL1, &eR1); AudioPanGains(-wallPan, &eL2, &eR2); for (i32 f = 0; f < frames; f++) { float mono = (mix[f*2+0] + mix[f*2+1]) * 0.5f; float wet = 0.0f; if (rev_wet >= 0.001f) wet = reverb_tick(mono); mix[f*2+0] = mix[f*2+0] * rev_dry + wet * rev_wet; mix[f*2+1] = mix[f*2+1] * rev_dry + wet * rev_wet; early_buf[early_idx] = mono; if (early_wet > 0.001f) { float t1 = early_buf[(early_idx - early_d1) & 16383]; float t2 = early_buf[(early_idx - early_d2) & 16383]; float t3 = early_buf[(early_idx - early_d3) & 16383]; mix[f*2+0] += (t1 * 0.50f * eL1 + t2 * 0.25f * eL2 + t3 * 0.35f) * early_wet; mix[f*2+1] += (t1 * 0.50f * eR1 + t2 * 0.25f * eR2 + t3 * 0.35f) * early_wet; } early_idx = (early_idx + 1) & 16383; } }
// static SynthVoice* SynAlloc() { for (u32 i = 0; i < MAX_SYNTH_VOICES; i++){ if (!syn_ch[i].active){return &syn_ch[i];} } return NULL; }   //TODO Actually make use of the synthesized audio engine to replace physics tinks, taps, clacks, hits, thuds, bumps.
// static float LP(float *s, float in, float rc){ *s += rc*(in-*s); return *s; }                              static float HP(float *s, float in, float rc){ return in - LP(s,in,rc); }          static float BP(float *s1,float *s2,float in,float rc){ float a=LP(s1,in,rc); return a-LP(s2,a,rc); }
// static float Phasor(float *ph, float freq){ *ph += freq/AUDIO_RATE; if(*ph>=1.0f) *ph-=1.0f; return *ph; } static float Osc(float *ph, float freq){ return vsinf(6.28318f*Phasor(ph,freq)); } static float FMOsc(float *c,float *m,float fc,float fm,float idx) { return vsinf(6.28318f*(Phasor(c,fc)+Osc(m,fm)*idx)); }
// static float GenLaserSS1(SynthVoice* v){float t=(float)v->frame / AUDIO_RATE; float env = vexp(-v->p[3]*t); float fc=v->p[0]*v->pitch*(1.0f + v->p[1]*t); float idx=4.0f*vexp(-35.0f*t); float tone=FMOsc(&v->s[0],&v->s[1],fc,v->p[2]*fc, idx); float click = (t < 0.012f) ? LP(&v->s[2], random_range(-1.0f,1.0f), 0.4f)*(1.0f - t/0.012f)*0.4f : 0.0f; return (tone + click) * env; } // p[0]=base_freq  p[1]=sweep_rate  p[2]=fm_rate_ratio  p[3]=decay
// static float GenDoor(SynthVoice* v){float t=(float)v->frame / AUDIO_RATE; float dur = (float)v->frames / AUDIO_RATE; float thud=vsinf(6.28318f * v->p[0]*v->pitch * t) * vexp(-8.0f*t) * 1.5f; float rc   = 0.08f + 0.05f*vsinf(6.28318f*3.0f*t); float hiss = BP(&v->s[0], &v->s[1], random_range(-1.0f,1.0f), rc) * 0.6f; return thud + hiss * vsinf(3.14159265f*(t/dur)); } // p[0]=pitch
// static float GenImpact(SynthVoice* v){float t=(float)v->frame / AUDIO_RATE; float env = vexp(-v->p[1]*t); if (v->frame%4==0) v->s[2] = random_range(-1.0f,1.0f); float noise = LP(&v->s[0], v->s[2], 0.3f); float ring  = vsinf(6.28318f * v->p[0]*v->pitch * t) * env; return noise*env*v->p[2] + ring*v->p[3]; } // p[0]=ring_freq  p[1]=decay  p[2]=noise_amt  p[3]=ring_amt
// static float GenBoom(SynthVoice* v){float env=vexp(-v->p[1]*(float)v->frame/AUDIO_RATE); return Osc(&v->s[0], v->p[0]*v->pitch)*env*0.7f + LP(&v->s[1],random_range(-1.0f,1.0f),0.15f)*env*0.8f; } // p[0]=rumble_freq  p[1]=decay
// static float GenHiss(SynthVoice* v){return HP(&v->s[0], random_range(-1.0f,1.0f), v->p[0]); }
// static float GenPipe(SynthVoice* v){return BP(&v->s[0], &v->s[1], random_range(-1.0f,1.0f), v->p[0]) * 2.0f; }
// static float GenShieldHit(SynthVoice* v) { float t      = (float)v->frame / AUDIO_RATE; float wobble = vsinf(6.28318f*12.0f*t)*60.0f; return Osc(&v->s[0], v->p[0]*v->pitch + wobble) * vexp(-v->p[1]*t); } // p[0]=freq  p[1]=decay
// static float GenFootstep(SynthVoice* v) {
//     float t=(float)v->frame / AUDIO_RATE, dur=(float)v->frames / AUDIO_RATE, raw = random_range(-1.0f,1.0f); v->s[0] += 0.12f*(raw*raw*raw*0.35f - v->s[0]); v->s[1] += 0.12f*(v->s[0] - v->s[1]); if (v->s[5] <= 0.0f) { if (random_range(0.0f,100.0f) < 35.0f) { v->s[5]=AUDIO_RATE*random_range(0.006f,0.018f); v->s[6]=random_range(0.4f,1.2f); } else {v->s[6] = 0.0f;} } else {v->s[5] -= 1.0f;}
//     float rc = (0.22f - 0.08f*(t/dur)) * v->pitch; v->s[2] += rc*(raw*v->s[6] - v->s[2]); v->s[3] += rc*(v->s[2] - v->s[3]); float thump = (t < 0.07f) ? raw*vsinf(3.14159265f*(t/0.07f))*0.8f : 0.0f; v->s[4] += 0.025f*(thump - v->s[4]); return v->s[1] + (v->s[2]-v->s[3])*1.5f + v->s[4];
// }
// 
// static float GenSandFootstep(SynthVoice* v) { float t=(float)v->frame / AUDIO_RATE; float env=vexp(-25.0f*t); float noise = 0.0f; if (v->frame%12==0) { float raw = random_range(-1.0f,1.0f); noise = (raw>0.0f?1.0f:-1.0f)*(raw*raw); if (t<0.05f && (random_range(0.0f,100.0f) > 85.0f) noise += random_range(-1.0f,1.0f)*0.75f; } v->s[0] += 0.25f*(noise - v->s[0]); v->s[1] += 0.25f*(v->s[0] - v->s[1]); return (v->s[0]-v->s[1])*env*2.0f;  }
// static float GenTapCase(SynthVoice* v) {
//     float t=(float)v->frame / AUDIO_RATE; float dur=(float)v->frames / AUDIO_RATE; if (v->frame%12==0) { float raw = random_range(-1.0f,1.0f); v->s[3] = (raw>0.0f?1.0f:-1.0f)*(raw*raw); if (t<0.06f && (random_range(0.0f,100.0f) > 75.0f) v->s[3] += random_range(-1.0f,1.0f)*0.75f; } if (v->frame%4==0) v->s[4] = random_range(-1.0f,1.0f); 
//     float rc=(0.35f-0.15f*(t/dur)) * v->pitch; v->s[0] += rc*(v->s[3]-v->s[0]); v->s[1] += rc*(v->s[0]-v->s[1]); v->s[2] += 0.04f*(v->s[4]-v->s[2]); return (v->s[0]-v->s[1])*vexp(-22.0f*t) + v->s[2]*vexp(-14.0f*t)*1.8f;
// }
// 
// static float GenPlasticTap(SynthVoice* v) { float t=(float)v->frame / AUDIO_RATE; float tr = random_range(-1.0f,1.0f) * vexp(-600.0f*t) * 0.5f; float f1 = 800.0f*v->pitch, f2 = 1100.0f*v->pitch; float bd = (vsinf(6.28318f*f1*t)*0.6f + vsinf(6.28318f*f2*t)*0.4f)*vexp(-45.0f*t)*0.4f; return tr + bd; }
// static float GenSparkSmall(SynthVoice* v) {
//     float t=(float)v->frame / AUDIO_RATE; float dur=(float)v->frames / AUDIO_RATE; float env = vexp(-14.0f*t); if (v->s[3]<=0.0f) { if (random_range(0.0f,100.0f) < 22.0f) { v->s[3]=AUDIO_RATE*random_range(0.004f,0.012f); v->s[4]=1.0f; v->s[5]=0.93f-0.15f*(t/dur); } else v->s[4] = 0.0f; } else { v->s[3]-=1.0f; v->s[4]*=v->s[5]; }
//     float active = (v->s[4]>0.01f) ? random_range(-1.0f,1.0f)*v->s[4] : 0.0f; v->s[1] += 0.28f*(active-v->s[1]); v->s[2] += 0.28f*(v->s[1]-v->s[2]); float thump = (t<0.08f) ? random_range(-1.0f,1.0f)*vsinf(3.14159265f*(t/0.08f)) : 0.0f; v->s[0] += 0.02f*(thump-v->s[0]); return ((v->s[1]-v->s[2])*3.5f + v->s[0]*1.2f)*env;
// }
// 
// static float GenCrackle(SynthVoice* v){float env=vexp(-v->p[1]*(float)v->frame/AUDIO_RATE); if(v->s[3]<=0.0f){if((i32)(random_range(0.0f,100.0f) < v->p[2]){v->s[3]=AUDIO_RATE*random_range(0.004f,0.012f); v->s[4]=1.0f; v->s[5]=0.93f;}else v->s[4]=0; }else{v->s[3]-=1.0f; v->s[4]*=v->s[5];} float active=(v->s[4]>0.01f) ? random_range(-1.0f,1.0f)*v->s[4] : 0; v->s[1]+=v->p[0]*(active-v->s[1]); v->s[2]+=v->p[0]*(v->s[1]-v->s[2]); return (v->s[1]-v->s[2])*3.5f*env;} // p[0]=rc  p[1]=decay  p[2]=burst_chance
// static float GenSine(SynthVoice* v) { return vsinf(6.28318f * v->p[0]*v->pitch * (float)v->frame/AUDIO_RATE); }
// static float GenClink(SynthVoice* v) { float t = (float)v->frame / AUDIO_RATE; return vsinf(6.28318f * v->p[0]*v->pitch * t) * vexp(-v->p[1]*t); } // p[0]=freq  p[1]=decay
// static float GenRing(SynthVoice* v) { // p[0]=fundamental_freq  p[1]=base_decay  p[2]=partial_spread  p[3]=noise_attack.  Partial ratios below approximate a cylindrical glass vessel.  s[0..3] = phasor state for 4 partials (no extra filter state needed)
//     float t=(float)v->frame / AUDIO_RATE; float f0=v->p[0] * v->pitch; float dec=v->p[1]; float sprd=v->p[2];/*how much faster upper partials decay vs fundamental*/ static const float ratios[4]={1.0f,2.76f,5.41f,8.93f},amps[4]={1.0f,0.35f,0.15f,0.06f}; /*Inharmonic partial ratios for glass, ratios approximate a cylindrical glass vessel.*/
//     float out=0.0f; for (u32 i = 0; i < 4; i++) { float decay_i=dec*(1.0f + i*sprd);/*upper partials decay faster*/ float env_i=vexp(-decay_i*t); out+=Osc(&v->s[i],f0*ratios[i])*amps[i]*env_i; } /*s[0..3] hold phasor state for each partial; s[4] is LP filter for click*/ return out + ((t < v->p[3]) ? LP(&v->s[4], random_range(-1.0f,1.0f), 0.35f) * (1.0f - t/v->p[3]) * 0.3f : 0.0f);
// }
// 
// static float GenBeakerThud(SynthVoice* v) {
//     float t=(float)v->frame / AUDIO_RATE; float f0=v->p[0]*v->pitch; static const float ratios[4]={1.0f,2.76f,5.41f,8.93f}, amps[4]={0.7f,0.25f,0.08f,0.03f}; float glass = 0.0f; for (u32 i = 0; i < 4; i++) { float decay_i = v->p[1] * (1.0f + i * 1.8f); glass += Osc((float*)&v->s[i], f0 * ratios[i]) * amps[i] * vexp(-decay_i * t); }
//     if (v->frame%4==0){v->s[4] = random_range(-1.0f,1.0f);} float floor_body = BP(&v->s[5], &v->s[6], v->s[4], v->p[2]) * vexp(-30.0f*t) * 1.4f; /*Floor body: noise burst filtered through BP at plastic panel resonance.  The floor resonates at ~200-400Hz for thin plastic panels.*/ return glass + floor_body + ((t < v->p[3]) ? LP(&v->s[7], random_range(-1.0f,1.0f), 0.4f)*(1.0f - t/v->p[3])*0.5f : 0.0f);
// }
// typedef struct { SynthFn fn; float dur, vol; float p[4]; } SynthPreset;
// static const SynthPreset SynthPresets[SND_COUNT] = {[SND_LASER_PISTOL]={GenLaserSS1,0.30f,0.55f,{900.0f,-1.8f,0.5f,10.0f}},[SND_LASER_RIFLE]={GenLaserSS1,0.40f,0.70f,{600.0f,-0.8f,0.4f,7.0f}},[SND_DOOR]={GenDoor,1.20f,0.65f,{50.0f,0,0,0}},[SND_IMPACT_GLASS]={GenImpact,0.50f,0.60f,{4500.0f,18.0f,0.3f,0.6f}},[SND_IMPACT_METAL]={GenImpact,0.50f,0.65f,{1800.0f,30.0f,0.5f,0.3f}},[SND_EXPLOSION]={GenBoom,1.00f,0.80f,{55.0f,3.5f,0,0}},
//                                                     [SND_HISS]={GenHiss,1.50f,0.35f,{0.12f,0,0,0}},[SND_PIPE]={GenPipe,1.50f,0.40f,{0.07f,0,0,0}},[SND_SHIELD_HIT]={GenShieldHit,0.35f,0.50f,{180.0f,8.0f,0,0}},[SND_FOOTSTEP]={GenFootstep,0.26f,0.70f,{0}},[SND_SAND_FOOTSTEP]={GenSandFootstep,0.30f,0.65f,{0}},[SND_TAP_CASE]={GenTapCase,0.25f,0.55f,{0}},[SND_PLASTIC_TAP]={GenPlasticTap,0.09f,0.50f,{0}},[SND_SPARK_SMALL]={GenSparkSmall,0.24f,0.50f,{0}},
//                                                     [SND_CRACKLE]={GenCrackle,2.00f,0.45f,{0.28f,2.5f,20.0f,0}},[SND_SINE]={GenSine,1.00f,0.50f,{440.0f,0,0,0}},[SND_CLINK]={GenClink,0.40f,0.50f,{1200.0f,12.0f,0,0}},[SND_BEAKER_CLINK]={GenRing,1.20f,0.50f,{2400.0f,4.0f,1.4f,0.008f}},[SND_BEAKER_THUD]={GenBeakerThud,0.60f,0.55f,{2200.0f,18.0f,0.06f,0.012f}}};
// typedef enum {SND_LASER_PISTOL=0,SND_LASER_RIFLE,SND_DOOR,SND_IMPACT_GLASS,SND_IMPACT_METAL,SND_EXPLOSION,SND_HISS,SND_PIPE,SND_SHIELD_HIT,SND_FOOTSTEP,SND_SAND_FOOTSTEP,SND_TAP_CASE,SND_PLASTIC_TAP,SND_SPARK_SMALL,SND_CRACKLE,SND_SINE,SND_CLINK,SND_BEAKER_CLINK,SND_BEAKER_THUD,SND_COUNT} SoundID;
//void play_synth(SoundID id, float vol, float pitch){if((u32)id >= SND_COUNT){return;} const SynthPreset* pr=&SynthPresets[id]; SynthVoice* v=SynAlloc(); if(!v){return;} *v=(SynthVoice){.fn=pr->fn,.frames=(u32)(AUDIO_RATE*pr->dur),.vol=pr->vol*vol,.pitch=pitch,.active=true}; v->p[0]=pr->p[0]; v->p[1]=pr->p[1]; v->p[2]=pr->p[2]; v->p[3]=pr->p[3];}
//void play_synth_at(SoundID id, float vol, float pitch, V3 pos){if ((u32)id >= SND_COUNT){return;} const SynthPreset* pr = &SynthPresets[id]; SynthVoice* v = SynAlloc(); if(!v){return;} *v = (SynthVoice){.fn=pr->fn,.frames=(u32)(AUDIO_RATE*pr->dur),.vol=pr->vol*vol,.pitch=pitch,.positional=true,.pos=pos,.active=true}; v->p[0]=pr->p[0]; v->p[1]=pr->p[1]; v->p[2]=pr->p[2]; v->p[3]=pr->p[3]; }
// Audio Mixing
static void wave_mix(wav_channel_t* w, float* mix, i32 frames) {
    float base=AppliedFXVol(w->volume); float volL=base, volR=base; float lpK=1.0f; bool muffle=false;
    if(w->positional){
        if(!PositionVisibleFromPlayerCell(w->pos.x,w->pos.z)){volL=0.0f; volR=0.0f;}
        else{
            float d=V3_Dist(w->pos,audHead); float att=vclamp(1.0f-d/20.0f,0.0f,1.0f);
            float gL,gR; AudioPanGains(AudioAzimuthPan(audHead,audRight,w->pos),&gL,&gR);
            u16 pc=PosGetCellCoords(audHead.x,audHead.z), sc=PosGetCellCoords(w->pos.x,w->pos.z);
            float occ=AudioOcclusion((u16)(pc % WORLDX),(u16)(pc / WORLDX),(u16)(sc % WORLDX),(u16)(sc / WORLDX));
            if(occ < 1.0f){muffle=true; lpK=0.10f+0.30f*occ;}
            volL=base*att*occ*gL; volR=base*att*occ*gR;
        }
    } else if(w->pan != 0.0f){float gL,gR; AudioPanGains(w->pan,&gL,&gR); volL=base*gL; volR=base*gR;}
    float step=(w->pitch==0.0f)?1.0f:__builtin_exp2f(w->pitch/12.0f);/*semitone offset -> resample rate; 0 = no shift*/
    for(i32 f=0;f<frames;++f){
        u32 i0 = (u32)w->frame_pos; if (i0 >= w->frame_count) { if (w->looping) { w->frame_pos = 0.0f; i0=0; } else { w->playing = false; WavReleaseSamples(w); break; } } u32 i1 = (i0 + 1 < w->frame_count) ? i0 + 1 : i0; float t = w->frame_pos - (float)i0;
        float l = w->samples[i0*2 + 0] + t*(w->samples[i1*2 + 0]-w->samples[i0*2 + 0]), r = w->samples[i0*2 + 1] + t*(w->samples[i1*2 + 1] - w->samples[i0*2 + 1]);
        if(muffle){w->lpL += lpK*(l-w->lpL); w->lpR += lpK*(r-w->lpR); l=w->lpL; r=w->lpR;} else {w->lpL=l; w->lpR=r;}
        mix[f*2 + 0] += l * volL; mix[f*2 + 1] += r * volR; w->frame_pos += step;
    }
}
static void audio_mix_period(i16 *out, i32 frames) {
    if (frames <= 0) { return; }/*backends may write a partial period so no device buffer space is wasted*/
    AudioRefreshBasis();
    static u32 pruneTick = 0;
    if (((++pruneTick) & 0x3FFu) == 0) { audioCachePrune(); }
    float mix[AUDIO_FRAMES*AUDIO_CHANNELS]; mset(mix,0,sizeof(float)*(size_t)frames*AUDIO_CHANNELS); for(u32 c=0;c<wav_count;c++){if(wav_ch[c].playing && wav_ch[c].samples){wave_mix(&wav_ch[c],mix,frames);}} u32 en=ext_count; for(u32 c=0;c<en;c++){if(ext_ch[c]->playing && ext_ch[c]->samples){wave_mix(ext_ch[c],mix,frames);}}
    for (u32 c=0;c<MAX_SYNTH_VOICES;c++) if(syn_ch[c].active)synth_mix(&syn_ch[c],mix,frames); synth_reverb_apply(mix,frames);
    float pcm[AUDIO_FRAMES*AUDIO_CHANNELS];
    {log_channel_t *lc = log_ch; if (lc) { if (!mp3_resampler_period(&lc->dec,&lc->resampler,frames,pcm)) { log_ch=NULL; mp3_uninit(&lc->dec); } else { float vol = AppliedMsgVol(1.0f); for(i32 f=0;f<frames;++f){ mix[f*2+0]+=pcm[f*2+0]*vol; mix[f*2+1]+=pcm[f*2+1]*vol; } } } }
    if (!mp3_paused) {
        for (u32 s = 0; s < 2; s++) {
            mp3_channel_t *m = mp3_ch[s]; if (!m || !m->open) { mp3_remaining[s]=0.0f; continue; } mp3_channel_t *fot = mp3_fade_out_target[s]; mp3_fade_out_target[s]=NULL; if (fot == m) { i32 fms = mp3_fade_out_ms[s]; float curvol = m->fade_vol; m->fade_step = (fms>0) ? -curvol/(AUDIO_RATE*fms/1000.0f) : -1.0f; m->fade_target = 0.0f; }
            if (!mp3_resampler_period(&m->dec,&m->resampler,frames,pcm)) { mp3_remaining[s]=0.0f; if (mp3_ch[s]==m){ mp3_ch[s]=NULL; mp3_uninit(&m->dec); } continue; }
            float fade_vol = m->fade_vol; float ft=m->fade_target, fs=m->fade_step; float fv = vclamp(fade_vol,0.0f,1.0f); float vol = videoPageClip ? vclamp(fv*SfxMaster() * 0.5f,0.0f,1.0f)/*intro/credits clip audio follows the master volume only, never the music slider*/ : AppliedMusicVol(fv); u64 decoded=m->resampler.phase>>32; if(m->total_frames && decoded>m->total_frames){decoded=m->total_frames;} m->frames_decoded=decoded; bool finished=false;
            for(i32 f=0;f<frames;++f){ mix[f*2+0]+=pcm[f*2+0]*vol; mix[f*2+1]+=pcm[f*2+1]*vol; if(fs!=0.0f){fade_vol += fs; if(fs>0&&fade_vol>=ft){fade_vol=ft; fs=0;}else if(fs<0.0f&&fade_vol<=ft){fade_vol=ft; fs=0; if(ft==0.0f)finished=true;}} }
            m->fade_vol=fade_vol; m->fade_step=fs; float rem = (!m->total_frames || decoded >= m->total_frames) ? 0.0f : (float)(m->total_frames - decoded) / (float)(m->src_rate ? m->src_rate : AUDIO_RATE);
            mp3_remaining[s] = rem; if (finished) { mp3_remaining[s]=0.0f; if (mp3_ch[s]==m){ mp3_ch[s]=NULL; mp3_uninit(&m->dec); } }
        }
    } for (u32 i = 0; i < (u32)frames * AUDIO_CHANNELS; i++) { float s = mix[i]; s = s > 1.0f ? 1.0f : (s < -1.0f ? -1.0f : s); out[i] = (i16)(s * 32767.0f); }
}
void play_wav_ext(const char *path,float volume,V3 pos,bool positional,float pitch) {
    if (!path || slen(path) < 1) { return; } char p[128]; sFormat(p,sizeof(p),"./Audio/%s.wav",path); bool isMp3=false; if(!OS_FileExists(p)){sFormat(p,sizeof(p),"./Audio/%s.mp3",path); isMp3=true;} i32 slot=GetFreeWavSlot(); if(slot==-1){DualLogWarn("Max WAV channels (%d) reached\n",MAX_CHANNELS); return;}
    float *buf=NULL; u32 frames=0; size_t sz=0; i32 cslot=audioCacheAcquire(p,isMp3,&buf,&frames,&sz); if(!buf){DualLogError("Failed to load%s\n",p); return;} wav_ch[slot] = (wav_channel_t){.samples=buf, .allocSize=sz, .frame_count=frames, .frame_pos=0, .volume=volume, .pitch=pitch, .looping=false, .positional=positional, .pos=pos, .playing=true, .cacheSlot=cslot};
}
void play_wav(const char *path,float volume,V3 pos,bool positional) { play_wav_ext(path,volume,pos,positional,0.0f);/*default pitch 0 = no adjustment*/ }
void play_message(const char *path) { char p[128]; sFormat(p,sizeof(p),"./Audio/%s.mp3",path); if (log_ch) { mp3_uninit(&log_ch->dec); log_ch=NULL; } static log_channel_t log_ch_store; log_channel_t *lc=&log_ch_store; if (!mp3_init_file(&lc->dec,p)) { DualLogError("Failed to load %s\n",p); return; } lc->src_rate=lc->dec.sampleRate; mp3_resampler_init(&lc->resampler,&lc->dec); log_ch=lc; }
void stop_message() { if (log_ch) { mp3_uninit(&log_ch->dec); log_ch=NULL; } }
void play_mp3(const char *path, i32 fade_ms) {
    i32 old=mp3_slot,s=mp3_slot ? 0 : 1; mp3_channel_t *oldm=mp3_ch[s]; if (oldm) { if(mp3_fade_out_target[s]==oldm) mp3_fade_out_target[s]=NULL; mp3_uninit(&oldm->dec); mp3_ch[s]=NULL; }
    static mp3_channel_t mp3_ch_store[2]; mp3_channel_t *m=&mp3_ch_store[s]; if (!mp3_init_file(&m->dec,path)) { DualLog("ERROR: Failed to load MP3 %s\n",path); return; }
    mp3_channel_t *cur=mp3_ch[old]; if(cur){mp3_fade_out_ms[old]=fade_ms; mp3_fade_out_target[old]=cur;} mp3_slot=s; m->src_rate = m->dec.sampleRate; m->total_frames = mp3_get_pcm_frame_count(&m->dec); mp3_seek_to_pcm_frame(&m->dec,0); mp3_resampler_init(&m->resampler,&m->dec);
    m->frames_decoded=0; m->open=true; float step=(fade_ms > 0) ? (1.0f - 0.0f) / (AUDIO_RATE * fade_ms / 1000.0f) : 0.0f; m->fade_vol=step == 0.0f ? 1.0f : 0.0f; m->fade_target=1.0f; m->fade_step = step; mp3_remaining[s] = (!m->total_frames) ? 1.0f : (float)m->total_frames / (float)(m->src_rate ? m->src_rate : AUDIO_RATE); mp3_ch[s]=m;
}
INLINE bool sEndsWith(const char *str, const char *suffix) { size_t n=slen(str), m=slen(suffix); if(n < m){return false;} for (size_t i=0;i<m;i++){ char a=str[n - m + i], b=suffix[i]; if(a >= 'A' && a <= 'Z'){a+=32;} if(b >= 'A' && b <= 'Z'){b+=32;} if(a != b){return false;} } return true; }
i32 SndInit(const char *path, wav_channel_t *w) { u32 frames; size_t sz=0; bool isMp3=sEndsWith(path,".mp3"); float* buf=NULL; i32 cslot=audioCacheAcquire(path,isMp3,&buf,&frames,&sz); if(!buf){return -1;} w->samples=buf; w->allocSize=sz; w->frame_count=frames; w->frame_pos=0; w->volume=1.0f; w->pitch=0.0f; w->looping=w->positional=false; w->playing=false; w->cacheSlot=cslot; w->pan=0.0f; w->lpL=0.0f; w->lpR=0.0f; return 0; }
void PlaySparkSound(V3 pos) { /*prop_sparkingwire: random spark at end of animation loop*/
    static const char* sparkSnds[3] = {"./Audio/ambient/sparks1.mp3","./Audio/ambient/sparks3.mp3","./Audio/ambient/sparks3.mp3"}; const char* sp = sparkSnds[random_range_u32(0,2)]; i32 slot = GetFreeWavSlot(); if(slot==-1) return; wav_channel_t w; if(SndInit(sp,&w)!=0) return; w.volume=AppliedFXVol(0.7f); w.positional = true; w.pos = pos; w.playing = true; wav_ch[slot] = w;
}
i32 SndStart(wav_channel_t* w) { w->frame_pos = 0; w->playing = true; u32 n = ext_count; for (u32 i=0;i<n;++i) if (ext_ch[i] == w) return 0; if (n < MAX_CHANNELS) { ext_ch[n] = w; ext_count = n+1; } return 0; }
void SndUninit(wav_channel_t* w) { if (w->samples) { WavReleaseSamples(w); } w->playing = false; u32 n = ext_count; for (u32 i=0;i<n;++i) if (ext_ch[i] == w) { ext_ch[i] = ext_ch[n-1]; ext_count = n-1; break; } }
void mp3_clear() { for (i32 i=0;i<2;i++) { mp3_fade_out_target[i]=NULL; mp3_channel_t *old=mp3_ch[i]; mp3_ch[i]=NULL; if (old) { mp3_uninit(&old->dec); } } mp3_slot=0; }
#if defined(_WIN32)
    typedef struct IMMDevice IMMDevice;    typedef struct IMMDevEnum IMMDevEnum;    typedef struct { unsigned long Data1; u16 Data2,Data3; u8 Data4[8]; } GUID;    typedef struct{ i32(__stdcall*q)(void*,const void*,void**); u32(__stdcall*a)(void*); u32(__stdcall*Release)(void*); i32(__stdcall* Activate)(void*,const void*,u32,void*,void**);} IMMDeviceVtbl;    struct IMMDevice{IMMDeviceVtbl*lpVtbl;};
    typedef struct{ i32(__stdcall*q)(void*,const void*,void**); u32(__stdcall*a)(void*); u32(__stdcall*Release)(void*); i32(__stdcall*e)(void*,int,u32,void**); i32(__stdcall*GetDefaultAudioEndpoint)(void*,int,int,IMMDevice**);}IMMDevEnumVtbl; struct IMMDevEnum{IMMDevEnumVtbl*lpVtbl;}; typedef struct IAudioClient IAudioClient; typedef struct IAudioRenderClient IAudioRenderClient; typedef struct{u16 t,n; u32 s,a; u16 b,w,c;}WAVEFORMATEX;
    typedef struct IAudioClientVtbl { i32 (__stdcall *QueryInterface)(void*, const void*,void**); u32 (__stdcall *AddRef)(void*); u32 (__stdcall *Release)(void*); i32 (__stdcall *Initialize)(void*,int,u32,i64,i64,const WAVEFORMATEX*,const void*); i32 (__stdcall *GetBufferSize)(void*,u32*); i32 (__stdcall *GetStreamLength)(void*,i64*); i32 (__stdcall *GetCurrentPadding)(void*,u32*);
    i32 (__stdcall *IsFormatSupported)(void*, int, const WAVEFORMATEX*, WAVEFORMATEX**); i32 (__stdcall *GetMixFormat)(void*,WAVEFORMATEX**); i32 (__stdcall *GetDevicePeriod)(void*,i64*,i64*); i32 (__stdcall *Start)(void*); i32 (__stdcall *Stop)(void*); i32 (__stdcall *Reset)(void*); i32 (__stdcall *SetEventHandle)(void*,void*); i32 (__stdcall *GetService)(void*,const void*,void**); } IAudioClientVtbl;
    struct IAudioClient { IAudioClientVtbl* lpVtbl; }; typedef struct IAudioRenderClientVtbl { i32 (__stdcall *QueryInterface)(void*,const void*,void**); u32 (__stdcall *AddRef)(void*); u32 (__stdcall *Release)(void*); i32 (__stdcall *GetBuffer)(void*,u32,u8**); i32 (__stdcall *ReleaseBuffer)(void*,u32,u32); } IAudioRenderClientVtbl;
    struct IAudioRenderClient { IAudioRenderClientVtbl* lpVtbl; }; typedef struct IUnknown IUnknown; typedef struct IUnknownVtbl { i32 (__stdcall *QueryInterface)(IUnknown* This, const GUID* riid, void** ppvObject); u32 (__stdcall *AddRef)(IUnknown* This); u32 (__stdcall *Release)(IUnknown* This); } IUnknownVtbl; struct IUnknown { const IUnknownVtbl* lpVtbl; };
    typedef struct {IAudioClient *client; IAudioRenderClient *render; u32 buffer_frames; i32 rate,channels,period_frames; bool open; } wasapi_dev_t;
    i32 WINAPI CoInitializeEx(void*,u32); i32 WINAPI CoCreateInstance(const GUID*,IUnknown*,u32,const GUID *const,void**); static wasapi_dev_t wasapi_devs[8]; static int wasapi_dev_count=0; static FHandle pcm_fds[8]; static i32 audfdcnt = 0; static const GUID IID_IAudioClient={0x1CB9AD4C,0xDBFA,0x4C32,{0xB1,0x78,0xC2,0xF5,0x68,0xA7,0x3,0xB2}}; static const GUID IID_IAudioRenderClient={0xF294ACFC,0x3146,0x4483,{0xA7,0xBF,0xAD,0xDC,0xA7,0xC2,0x60,0xE2}};
    static const GUID CLSID_MMDeviceEnumerator_ = {0xBCDE0395,0xE52F,0x467C,{0x8E,0x3D,0xC4,0x57,0x92,0x91,0x69,0x2E}}; static const GUID IID_IMMDevEnum_ = {0xA95664D2,0x9614,0x4F35,{0xA7,0x46,0xDE,0x8D,0xB6,0x36,0x17,0xE6}};
    void AudioUpdateMix() {
        if(!audfdcnt){return;} u32 room=AUDBUF_SIZE; bool have=false;/*GetBufferSize can differ from the requested AUDBUF_SIZE, so query every open device instead of assuming*/
        for(int i=0;i<wasapi_dev_count;i++){ wasapi_dev_t *w=&wasapi_devs[i]; if(!w->open){continue;} u32 pad=0; w->client->lpVtbl->GetCurrentPadding(w->client,&pad); u32 cap=w->buffer_frames ? w->buffer_frames : AUDBUF_SIZE; if(pad>cap){pad=cap;} u32 space=cap-pad; if(space<room){room=space;} have=true; }
        if(!have || !room){return;} i16 b[AUDIO_FRAMES * AUDIO_CHANNELS];
        while(room){ u32 frames=room<AUDIO_FRAMES?room:AUDIO_FRAMES; audio_mix_period(b,(i32)frames);
            for(int i=0;i<wasapi_dev_count;i++){ wasapi_dev_t *w=&wasapi_devs[i]; u8* d; if(!w->open){continue;} if((i32)w->render->lpVtbl->GetBuffer(w->render,frames,&d)<0){w->client->lpVtbl->Stop(w->client); w->client->lpVtbl->Reset(w->client); w->client->lpVtbl->Start(w->client);}else{mcpy(d,b,frames*w->channels*2); w->render->lpVtbl->ReleaseBuffer(w->render,frames,0);} }
            room-=frames;
        }
    }
    static int wasapi_init_device(IMMDevice *dev,int r,int ch,int period_frames,int p) {
        if(wasapi_dev_count>=8){return -1;} wasapi_dev_t *w=&wasapi_devs[wasapi_dev_count]; i32 hr=dev->lpVtbl->Activate(dev,&IID_IAudioClient,23,NULL,(void**)&w->client); if(((i32)(hr)<0)){DualLogError("WASAPI init failed, %u\n",hr); return -1;}
        WAVEFORMATEX fmt = {1,(u16)ch,(u32)r,(u32)(r*ch*2),(u16)(ch*2),16,0}; i64 buf_dur = (i64)(period_frames*p)*10000000LL/r; hr = w->client->lpVtbl->Initialize(w->client,0,524288,buf_dur,0,&fmt,NULL); if(((i32)(hr)<0)){w->client->lpVtbl->Release(w->client); return -1;}
        w->client->lpVtbl->GetBufferSize(w->client,&w->buffer_frames); hr = w->client->lpVtbl->GetService(w->client,&IID_IAudioRenderClient,(void**)&w->render); if(((i32)(hr)<0)){ w->client->lpVtbl->Release(w->client); return -1;} w->client->lpVtbl->Start(w->client);w->rate=r; w->channels=ch; w->period_frames=period_frames; w->open=true; return wasapi_dev_count++;
    }
    void InitAudio() {
        CoInitializeEx(0,0); IMMDevEnum *en; IMMDevice *dev; if (CoCreateInstance(&CLSID_MMDeviceEnumerator_,0,23,&IID_IMMDevEnum_,(void**)&en) < 0) { DualLogError("CoCreateInstance fail\n"); return; }
        i32 hr = en->lpVtbl->GetDefaultAudioEndpoint(en,0,0,&dev); en->lpVtbl->Release(en); if (hr >= 0 && dev) { int idx = wasapi_init_device(dev,AUDIO_RATE,AUDIO_CHANNELS,AUDIO_FRAMES,AUDIO_PERIODS); dev->lpVtbl->Release(dev); if (idx >= 0) { pcm_fds[0] = (FHandle)(intptr_t)100; audfdcnt = 1; return; } } DualLogError("No WASAPI device\n");
    }
#else // Linux
    typedef void snd_pcm_t; typedef int (*pfnspo)(snd_pcm_t**,const char*,int,int); typedef int (*pfnspw)(snd_pcm_t*,const void*,u32); typedef int (*pfnspr)(snd_pcm_t*,int,int); typedef int (*pfnspp)(snd_pcm_t*); typedef int (*pfnsphpa)(snd_pcm_t*,void*); typedef int (*pfnsphpsa)(snd_pcm_t*,void*,u32); 
    typedef int (*pfnsphpsf)(snd_pcm_t*,void*,int); typedef int (*pfnsphp)(snd_pcm_t*,void*);  typedef int (*pfnsphpsc)(snd_pcm_t*, void*,u32); typedef int (*pfnsphpsrn)(snd_pcm_t*,void*,u32*,int*); typedef int (*pfnsphpspsn)(snd_pcm_t*,void*,u64*,int*); typedef int (*pfnsphpspn)(snd_pcm_t*,void*,u32*,int*); typedef int (*pfnspa)(snd_pcm_t*);
    typedef int (*pfnspnb)(snd_pcm_t*, int); static snd_pcm_t *apcm; static pfnspw snd_pcm_writei; static pfnspr snd_pcm_recover; static pfnspa snd_pcm_avail_update;
    static bool alsa_try_open_default() {
        void *so=dlopen("libasound.so.2",2); if(!so){so=dlopen("libasound.so",2);} if(!so){DualLogError("no ALSA\n"); return false;} pfnspo spo=dlsym(so,"snd_pcm_open"); pfnsphpa sphpa=dlsym(so,"snd_pcm_hw_params_any"); pfnsphpsa sphpsa=dlsym(so,"snd_pcm_hw_params_set_access"); pfnsphpsf sphpsf=dlsym(so,"snd_pcm_hw_params_set_format");
        pfnsphpsc sphpsc=dlsym(so,"snd_pcm_hw_params_set_channels"); pfnsphpsrn sphpsrn=dlsym(so,"snd_pcm_hw_params_set_rate_near"); pfnsphpspsn sphpspsn=dlsym(so,"snd_pcm_hw_params_set_period_size_near"); pfnsphpspn sphpspn=dlsym(so,"snd_pcm_hw_params_set_periods_near"); pfnsphp snd_pcm_hw_params=dlsym(so,"snd_pcm_hw_params"); snd_pcm_writei=dlsym(so,"snd_pcm_writei");
        pfnspnb spn=dlsym(so, "snd_pcm_nonblock"); snd_pcm_recover=dlsym(so,"snd_pcm_recover"); snd_pcm_avail_update=dlsym(so,"snd_pcm_avail_update"); pfnspp spp=dlsym(so,"snd_pcm_prepare"); int r=spo(&apcm,"default",0,0); if(r<0){DualLogError("snd_pcm_open('default') failed: %d\n",r); return false;} u8 hwp_buf[640]; void *hwp=hwp_buf;
        if((r=sphpa(apcm,hwp))<0){DualLogError("hw_params_any failed\n"); return false;} if((r=sphpsa(apcm,hwp,3))<0){DualLogError("set_access failed\n"); return false;} if((r=sphpsf(apcm,hwp,2))<0){DualLogError("set_format S16_LE failed\n"); return false;} if((r=sphpsc(apcm,hwp,AUDIO_CHANNELS))<0){DualLogError("set_channels(%d) failed\n",AUDIO_CHANNELS); return false;}
        u32 rate=AUDIO_RATE; int dir=0; if((r=sphpsrn(apcm,hwp,&rate,&dir))<0){DualLogError("set_rate(%u) failed\n",AUDIO_RATE); return false;} u64 period=AUDIO_FRAMES; dir=0; if((r=sphpspsn(apcm,hwp,&period,&dir))<0){DualLogError("set_period_size(%d) failed\n",AUDIO_FRAMES); return false;} u32 periods=AUDIO_PERIODS; dir=0;
        if((r=sphpspn(apcm,hwp,&periods,&dir))<0){DualLogError("set_periods(%d) failed\n",AUDIO_PERIODS); return false;} if ((r=snd_pcm_hw_params(apcm,hwp))<0){DualLogError("hw_params apply failed\n"); return false;} if((r=spp(apcm))<0){DualLogError("snd_pcm_prepare failed\n"); return false;} if ((r=spn(apcm,1)) < 0){DualLogError("spn failed:%d\n",r); return false;} return true;
    }
    void AudioUpdateMix() {
        if(!apcm){return;} i16 b[AUDIO_FRAMES*AUDIO_CHANNELS]; u32 budget=AUDBUF_SIZE;
        for(i32 guard=0;guard<32 && budget;guard++){ int a=snd_pcm_avail_update(apcm); if(a<0){if(snd_pcm_recover(apcm,a,1)<0){return;} continue;} if(a<=0){return;} u32 frames=(u32)a<(u32)AUDIO_FRAMES ? (u32)a : AUDIO_FRAMES; if(frames>budget){frames=budget;} audio_mix_period(b,(i32)frames); u32 off=0,left=frames; while(left>0){int r=snd_pcm_writei(apcm,b+off*AUDIO_CHANNELS,left); if(r==-11/*EAGAIN*/){return;} if(r<0){if(snd_pcm_recover(apcm,r,1)<0){return;} continue;} if(!r){return;} off+=(u32)r; left-=(u32)r;} budget-=frames; }
    }
    void InitAudio() { if (!alsa_try_open_default()) { DualLogError("Audio: no output device found\n"); return; } }
#endif
// Looping Ambients SFX System
typedef struct { wav_channel_t sound; u32 loaded; } AmbientSlot; typedef struct { float vol; const char* filename; } AmbientDef; static u16 ambReg[MAXAMB]; static AmbientSlot ambientSlots[MAXAMB] = {0}; static u16 ambs=0;
static const AmbientDef ambientSounds[] = {{0.05f,"airhiss"},{0.20f,"clicker"},{0.4f,"compressor"},{0.2f,"dishwasher"},{0.5f,"drip_amb"},{0.3f,"fan1"},{0.3f,"generator_gas"},{0.3f,"gurgle"},{0.6f,"icemaker"},{0.2f,"intake"},{0.4f,"lathe"},{0.1f,"lev3loop1"},{0.1f,"lev3loop2"},{0.1f,"lev3loop3"},{0.1f,"lev3loop4"},{1.0f,"liquid_bubble"},{0.4f,"lava2"},{0.4f,"rain"},{0.4f,"machgear_loop"},{0.8f,"machine_ambience"},{0.6f,"machine_go"},{1.0f,"machine_humamb7"},{0.4f,"machine_humlonoise"},
                                           {0.4f,"machine_loop1"},{0.4f,"machine_loop2"},{0.4f,"machinea1"},{0.8f,"machinevat_loop"},{0.02f,"steam_loop" },{0.65f,"pipewater_loop"},{0.3f,"powerloom"},{0.2f,"pump"},{0.05f,"pump2"},{0.55f,"rain"},{0.1f,"steam_loop"},{0.5f,"washing_machine"}};
void MixAmbs() {
    AudioRefreshBasis();
    u32 loadsLeft = 1;
    u32 defCount = sizeof(ambientSounds)/sizeof(ambientSounds[0]);
    float nearDist[sizeof(ambientSounds)/sizeof(ambientSounds[0])];
    u16 nearIdx[sizeof(ambientSounds)/sizeof(ambientSounds[0])];
    for (u32 d = 0; d < defCount; ++d) { nearDist[d] = 7.68f; nearIdx[d] = 0xFFFF; }
    for (u16 i=0;i<ambs;++i) {
        u16 a=ambReg[i]; u32 j=(u32)World.instances[a].index-621u; if (j>=defCount) continue;
        float d = V3_Dist(World.position[PLAYER1],World.position[ambReg[i]]);
        if (d < 7.68f && PositionVisibleFromPlayerCell(World.position[ambReg[i]].x,World.position[ambReg[i]].z) && d < nearDist[j]) { nearDist[j] = d; nearIdx[j] = a; }
    }
    for (u32 d = 0; d < defCount; ++d) {
        AmbientSlot* slot = &ambientSlots[d]; const AmbientDef* def = &ambientSounds[d];
        if (nearDist[d] >= 7.68f) { if (slot->sound.playing) slot->sound.playing = false; slot->sound.pan = 0.0f; continue; }
        if (!slot->loaded) { if (!loadsLeft) { continue; } loadsLeft--; SndUninit(&slot->sound); char p[512]; sFormat(p,sizeof(p),"./Audio/ambient/%s.mp3",def->filename); if(SndInit(p,&slot->sound) != 0) { continue; } if (((float)slot->sound.frame_count / (float)AUDIO_RATE) <= 0.0f) { SndUninit(&slot->sound); continue; } slot->sound.looping = true; slot->loaded = 1; }
        if (!slot->sound.playing) { SndStart(&slot->sound); }
        slot->sound.volume = (def->vol * (nearDist[d] <= 1.0f ? 1.0f : (7.68f - nearDist[d]) / 6.68f));
        slot->sound.pan = AudioAzimuthPan(audHead, audRight, World.position[nearIdx[d]]);
    }
}
void ResetLevelAudio(){ambs=0; mset(ambReg,0,MAXAMB*sizeof(u16)); for(u32 s=0;s<MAXAMB;++s){if(ambientSlots[s].loaded){ambientSlots[s].sound.playing=false;}} for(u16 i=INSTS_1ST_IDX;i<World.instCount;++i){if(IdxIsAmbient(World.instances[i].index)){ambReg[ambs]=i; ambs++; if(ambs>=MAXAMB){DualLogError("Ambients %u > %u!\n",ambs,MAXAMB); break;}}}}
void SndClearAll() { for (u32 i=0;i<wav_count;++i) { if (wav_ch[i].playing) SndUninit(&wav_ch[i]); } for (u32 s=0;s<MAXAMB;++s) { ambientSlots[s].sound.playing=false; } ext_count=0; if (log_ch) { mp3_uninit(&log_ch->dec); log_ch=NULL; } mset(rev_buf,0,sizeof(rev_buf)); mset(ap_buf,0,sizeof(ap_buf)); mset(rev_lp,0,sizeof(rev_lp)); mset(early_buf,0,sizeof(early_buf)); early_wet=0.0f; early_idx=0; }
// Music System
static const char *loopMusic[MAX_LEVELS] = {"track0","track1","track2","track3","track2","track0","track6","track0","track8","","track10","track10","track10","track13"},*cyberMusic[13] = {"THM10-02_cyberstart","THM10-01_cyber1","THM10-03_cyber2","THM10-04_cyber3","THM10-05_cyber4","THM10-06_cyber5","THM10-07_cyber6","THM10-08_cyber7","THM10-09_cyber8"}, *dieMusic = "THM0-17_death", *elevMusic = "THM7-01_elevator1",
                  *reactorMusic[13] = {"THM4-01_reactorcombat1","THM4-02_reactorcombat2","THM4-03_reactorcombat3","THM4-04_reactorcombat4","THM4-05_reactorwalkingatocombat","THM4-06_reactorwalkingbtocombat","THM4-09_reactorwalkinga1","THM4-10_reactorwalkinga2","THM4-11_reactorwalkingb1","THM4-12_reactorwalkingb2","THM4-13_reactorwalkingb3","THM4-14_reactorwalkingc1","THM4-15_reactorwalkingc2"},
                  *medMusic[11] = {"THM1-19_medicalstart","THM1-01_medicalwalking1","THM1-02_medicalwalking2","THM1-03_medicalwalking3","THM1-04_medicalwalking4","THM1-05_medicalcombat1","THM1-06_medicalcombat2","THM1-07_medicalcombat3","THM1-08_medicalcombat4","THM1-09_medicalcombat5","THM1-10_medicalcombat6"},
                  *sciMusic[10] = {"THM3-17_sciencestart","THM3-03_science1","THM3-04_science2","THM3-05_science3","THM3-06_science4","THM3-07_science5","THM3-08_science6","THM3-09_science7","THM3-01_scienceaction1","THM3-02_scienceaction2"},
                  *execMusic[13] = {"THM2-11_executive1","THM2-12_executive2","THM2-13_executive3","THM2-08_executive4","THM2-09_executive5","THM2-10_executive6","THM2-04_executive2","THM2-05_executive3","THM2-06_executivefluterlude","THM2-07_executivefluterludewithguitar","THM2-01_executiveaction3","THM2-02_executiveaction4","THM2-03_executiveaction5"},
                  *groveMusic[24] = {"THM5-07_groveaction1","THM5-08_groveaction1","THM5-09_groveaction2","THM5-10_groveaction3","THM5-11_groveaction4","THM5-12_groveaction5","THM5-13_groveaction6","THM5-14_groveaction7","THM5-15_groveaction8","THM5-33_grove1","THM5-34_grove2","THM5-38_grove3","THM5-39_grove4","THM5-40_grove5","THM5-35_grove99","THM5-36_grove100","THM5-37_grove101","THM5-41_grove102","THM5-42_grove103","THM5-01_grove105","THM5-02_grove106",
                                     "THM5-03_grove107","THM5-04_grove108","THM5-05_grove109"},
                  *securityMusic[19] = {"THM6-05_securityaction1","THM6-06_securityaction2","THM6-07_securityaction3","THM6-08_securityaction4","THM6-09_securityaction5","THM6-10_securityaction6","THM6-01_security1","THM6-02_security2","THM6-03_security3","THM6-04_security4","THM6-11_security100","THM6-12_security101","THM6-13_security1","THM6-14_security2","THM6-15_security3","THM6-17_security4","THM6-18_security5","THM6-19_security6","THM6-20_security7"},
                  *reviveMusic[MAX_LEVELS] = {"THM4-18_reactorrevive","THM1-18_medicalrevive","THM3-19_sciencerevive","THM3-19_sciencerevive","THM3-19_sciencerevive","THM1-18_medicalrevive","THM2-18_executiverevive","THM4-18_reactorrevive","THM6-22_securityrevive","THM1-18_medicalrevive","THM2-18_executiverevive","THM2-18_executiverevive","THM2-18_executiverevive","THM1-18_medicalrevive"},
                  *distrtMusic[MAX_LEVELS] = {"THM6-49_securitydistorted","THM1-48_medicaldistorted","THM3-49_sciencedistorted","THM3-49_sciencedistorted","THM1-48_medicaldistorted","THM1-48_medicaldistorted","THM2-46_executivedistorted","THM1-48_medicaldistorted","THM6-49_securitydistorted","THM1-48_medicaldistorted","THM1-48_medicaldistorted","THM1-48_medicaldistorted","THM1-48_medicaldistorted","THM10-41_cyberdistorted"};
const char* GetCorrespondingLevelClip(TrackType ttype) {
    switch(ttype) { case TT_Revive: return reviveMusic[World.curLev]; case TT_Die: return dieMusic; case TT_Elev: return elevMusic; case TT_Distortion: return distrtMusic[World.curLev]; }/*Override types*/
    static const struct { const char** tracks; u8 entry,combatMin,combatMax,walkMin,walkMax; } lists[]={{reactorMusic,6,0,5,6,12},{medMusic,0,5,10,1,4},{sciMusic,0,8,9,1,7},{securityMusic,9,0,5,6,18},{execMusic,0,9,12,0,9},{groveMusic,19,0,8,9,23}}; static const u8 levelList[MAX_LEVELS]={0,1,2,255,2,0,4,0,3,255,5,5,5,255};
    u8 li=World.curLev<MAX_LEVELS ? levelList[World.curLev] : 255;
    if (li<sizeof(lists)/sizeof(lists[0])) { if (World.Sys_Music.levelEntry) return lists[li].tracks[lists[li].entry]; bool combat=ttype==TT_Combat; return lists[li].tracks[random_range_u8(combat ? lists[li].combatMin : lists[li].walkMin,combat ? lists[li].combatMax : lists[li].walkMax)]; }
    if (World.curLev == 13) { if (World.Sys_Music.levelEntry) { return cyberMusic[0]; } if (World.Sys_Music.cyberTube) { return cyberMusic[random_range_u8(4,7)]; } if (random_range(0.0f,1.0f) < 0.5f) { return cyberMusic[random_range_u8(1,4)]; } return cyberMusic[8]; }     return "THM1-01_medicalwalking1";
}
void PlayTrack(TrackType ttype, MusicType mtype) {
    const char *clip; bool dynamic = Sys_Settings.DynamicMusic;
    if (dynamic) { if (mtype == MT_Override) mp3_clear(); clip = GetCorrespondingLevelClip(ttype); }
    else if (mtype == MT_Override) { switch (ttype) { case TT_Revive : clip = reviveMusic[World.curLev]; break; case TT_Die: clip = dieMusic; break; case TT_Elev: clip = elevMusic; break; case TT_Distortion: clip = distrtMusic[World.curLev]; break; default: return; } }
    else { if (World.curLev == 9) return; clip = loopMusic[World.curLev]; }
    char p[128]; sFormat(p,sizeof(p),dynamic || mtype == MT_Override ? "./Audio/music/%s.mp3" : "./Audio/music/looped/%s.mp3",clip); play_mp3(p,dynamic ? 50 : 0); if (dynamic && !World.Sys_Music.elevator) World.Sys_Music.levelEntry = false;
}
void UpdateAudio() {
    if (!World.paused && !World.menuActive) {MixAmbs();} if ((World.paused && !World.menuActive) || (!Sys_Settings.VolumeMusic && !videoPageClip)) { mp3_paused = true; return; }
    mp3_paused = false; u32 zone = World.Sys_Music.inZone ? (((u32)World.Sys_Music.zoneTrack & 0xFFu) | ((u32)World.Sys_Music.zoneMusic << 8)) : 0u; if (!zone && (World.Sys_Music.elevator || World.Sys_Music.distortion)) zone = (u32)(World.Sys_Music.distortion ? TT_Distortion : TT_Elev) | ((u32)MT_Override << 8);
    static u32 musicZoneLast = 0U; bool zoneChanged=(zone!=musicZoneLast); musicZoneLast=zone;
    if (zoneChanged && !World.menuActive) { if (zone) { PlayTrack((TrackType)(zone&0xFFu),(MusicType)((zone>>8)&0xFFu)); return; } PlayTrack(TT_Walking,MT_Walking); return; }
    float remaining = mp3_remaining[mp3_slot]; if (remaining > 0.05f){return;}
    if (videoPageClip) { play_mp3(videoPageClip,150); return; }
    if (World.menuActive) { play_mp3("./Audio/music/TITLOOP-00_menu.mp3",1500); return; }
    if (World.pauseRelativeTime - World.invP1.justFired < 15.0f && !World.Sys_Music.inZone && World.Sys_Music.combatImpulseFinished < World.pauseRelativeTime) { PlayTrack(TT_Combat,MT_Override); World.Sys_Music.combatImpulseFinished = World.pauseRelativeTime + 20.0f; return; }
    if (World.Sys_Music.inZone){ if (zone) { PlayTrack((TrackType)(zone&0xFFu),(MusicType)((zone>>8)&0xFFu)); return; } }
    PlayTrack(TT_Walking,MT_Walking);
}
