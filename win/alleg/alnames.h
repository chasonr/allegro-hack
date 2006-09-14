#if 0 /* not yet ready */
struct monsub {
    int role_pm;
    int race_pm;
    int gender;
    int aln;
    BITMAP *tile;
};

struct monsub mon_subs[100];
#endif

static const char *substnames[] = {
                "dummy",    /* dummy entry, the first substitute must be 1 */

                "mon\\arc.bmp @ 33",  
                "mon\\bar.bmp @ 33",  
                "mon\\hea.bmp @ 33",  
                "mon\\kni.bmp @ 33",  
                "mon\\mon.bmp @ 33",  
                "mon\\ran.bmp @ 33",  
                "mon\\rog.bmp @ 33",  
                "mon\\sam.bmp @ 33",  
                "mon\\tou.bmp @ 33",  
                "mon\\wiz.bmp @ 33",  
                "mon\\priests.bmp @ 0",
                "mon\\priests.bmp @ 33",
                "mon\\priests.bmp @ 66",
                "mon\\priests.bmp @ 99",
                "mon\\priests.bmp @ 132",
                "mon\\priests.bmp @ 165",

                "subs\\altarl.bmp", /* lawful altar */
                "subs\\altarn.bmp", /* neutral altar */
                "subs\\altarc.bmp", /* chaotic altar */
                "subs\\altarm.bmp", /* Moloch's altar */

                "subs\\a_excal.bmp", /* Excalibur */
                "subs\\a_vorpy.bmp", /* Vorpal Blade */
                "subs\\a_gs.bmp",    /* Grayswandir */
                "subs\\a_mojo.bmp",  /* Mjollnir */
                "subs\\a_frost.bmp", /* Frost Brand */
                "subs\\a_fire.bmp",  /* Fire Brand */
                "subs\\a_sun.bmp",   /* Sunsword */

                "subs\\a_detect.bmp", /* Orb of Detection */
                "subs\\a_heart.bmp",  /* Heart of Ahriman */
                "subs\\a_might.bmp",  /* Sceptre of Might */
                "subs\\a_staff.bmp",  /* Staff of Aesculapius */
                "subs\\a_mirror.bmp", /* Magic Mirror of Merlin */
                "subs\\a_eyes.bmp",   /* Eyes of the Overworld */
                "subs\\a_mitre.bmp",  /* Mitre of Holiness */
                "subs\\a_diana.bmp",  /* Longbow of Diana */
                "subs\\a_key.bmp",    /* Master Key of Thievery */
                "subs\\a_card.bmp",   /* Platinum Yendorian Express Card */
                "subs\\a_fate.bmp",   /* Orb of Fate */
                "subs\\a_eye.bmp"     /* Eye of the Aethiopica */
};

#define SUB_ARCF    1 
#define SUB_BARF    2 
#define SUB_HEAF    3 
#define SUB_KNIF    4 
#define SUB_MONF    5 
#define SUB_RANF    6 
#define SUB_ROGF    7 
#define SUB_SAMF    8 
#define SUB_TOUF    9 
#define SUB_WIZF    10
#define SUB_PLM     11
#define SUB_PLF     12
#define SUB_PNM     13
#define SUB_PNF     14
#define SUB_PCM     15
#define SUB_PCF     16
#define SUB_ALTARL  17
#define SUB_ALTARN  18
#define SUB_ALTARC  19
#define SUB_ALTARM  20

#define SUB_EXCALIBUR       21
#define SUB_VORPAL_BLADE    22
#define SUB_GRAYSWANDIR     23
#define SUB_MJOLLNIR        24
#define SUB_FROST_BRAND     25
#define SUB_FIRE_BRAND      26
#define SUB_SUNSWORD        27

#define SUB_ARC_ART     28
#define SUB_BAR_ART     29
#define SUB_CAV_ART     30
#define SUB_HEA_ART     31
#define SUB_KNI_ART     32
#define SUB_MON_ART     33
#define SUB_PRI_ART     34
#define SUB_RAN_ART     35
#define SUB_ROG_ART     36
#define SUB_TOU_ART     37
#define SUB_VAL_ART     38
#define SUB_WIZ_ART     39

#define NUM_SUBSTITUTES  40

BITMAP *substitutes[NUM_SUBSTITUTES];

static const char *enames[] = {
        "gasspore",
        "magblast",
        "fireball",
        "snowball",
        "sleepexp",
        "dthfield",
        "balllit",
        "poisball",
        "acidball"
};

static const char *anames[] = {
        "attack",       
        "heal",         
        "divine",       
        "enchant",      
        "cleric",       
        "escape",       
        "matter",       
        "fail",         
        "techaura",     
        "shield"        
};
 
#define AURA_FAIL       7
#define AURA_TECH       8
#define AURA_SHIELD     9
#define NUM_AURAS       10
