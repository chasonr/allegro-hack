#include "anethack.h"
/* #include "loadfont.h" */

uchar gammalut[] = { 
 0,   16,  22,  27,  32,  35,  39,  42,  45,  48,  50,  53,  55,  57,  59,  61,
 64,  65,  67,  69,  71,  73,  75,  76,  78,  80,  81,  83,  84,  86,  87,  89,
 90,  91,  93,  94,  96,  97,  98,  99, 101, 102, 103, 104, 106, 107, 108, 109,
110, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122, 123, 124, 125, 126, 
127, 128, 129, 130, 131, 132, 133, 134, 135, 136, 137, 138, 139, 140, 141, 142, 
143, 144, 144, 145, 146, 147, 148, 149, 150, 150, 151, 152, 153, 154, 155, 155, 
156, 157, 158, 159, 160, 160, 161, 162, 163, 163, 164, 165, 166, 167, 167, 168, 
169, 170, 170, 171, 172, 173, 173, 174, 175, 176, 176, 177, 178, 178, 179, 180, 
181, 181, 182, 183, 183, 184, 185, 185, 186, 187, 187, 188, 189, 189, 190, 191, 
192, 192, 193, 193, 194, 195, 195, 196, 197, 197, 198, 199, 199, 200, 201, 201,
202, 203, 203, 204, 204, 205, 206, 206, 207, 208, 208, 209, 209, 210, 211, 211,
212, 212, 213, 214, 214, 215, 215, 216, 217, 217, 218, 218, 219, 219, 220, 221,
221, 222, 222, 223, 224, 224, 225, 225, 226, 226, 227, 227, 228, 229, 229, 230,
230, 231, 231, 232, 232, 233, 234, 234, 235, 235, 236, 236, 237, 237, 238, 238,
239, 240, 240, 241, 241, 242, 242, 243, 243, 244, 244, 245, 245, 246, 246, 247,
247, 248, 248, 249, 244, 250, 250, 251, 251, 252, 252, 253, 253, 254, 254, 255
};

boolean DEBUG;

BITMAP  *tempbitmap;

/* using a null pointer for the palette causes problems in pure dos */
/* thanks to Slash'EM's Warren Cheung for pointing this out */
static PALETTE loadpal;

int     cache_misses = 0;
int     cache_hits = 0;
int     failures = 0;

BITMAP *gamma_correct(BITMAP *orig)
{
    if(allegro_gamma)
    {
        BITMAP *dest = create_bitmap(orig->w,orig->h);
        register int x,y;
        register long color;
        int r,g,b;

        for(y = 0; y < orig->h; y++)
            for(x = 0; x < orig->w; x++)
            {
                color = getpixel(orig, x,y);
                if(color != makecol (255,0,255))
                {
                    r = getr(color);
                    g = getg(color);
                    b = getb(color);

                    r = (gammalut[r]*allegro_gamma + r*(10-allegro_gamma))/10;
                    g = (gammalut[g]*allegro_gamma + g*(10-allegro_gamma))/10;
                    b = (gammalut[b]*allegro_gamma + b*(10-allegro_gamma))/10;

                    putpixel(dest, x, y, makecol(r, g, b));
                }
                else
                    putpixel(dest, x, y, color);
            }
        destroy_bitmap(orig);
        orig = dest;
    }
    return orig;
}

BITMAP* nh_load_bitmap(char *filename)
{
    BITMAP *bitmap = load_bitmap(filename, loadpal);
    if(bitmap)
        bitmap = gamma_correct(bitmap);
    return bitmap;
}
 
BITMAP* load_tile(char *filename)
{
        char            *bufp;
        static char     *lastfilename;
        int             yoffset;
        BITMAP          *tile = create_bitmap (TILESZ, TILESZ);

        /* find the '=' or ':' */
        bufp = index(filename, '@');

        if (!bufp)
                yoffset = 0;
        else
        {
                *bufp = '\0';
                bufp++; /* we only want what's after the '@' */

                /* skip  whitespace between '=' and value */
                do { ++bufp; } while (isspace(*bufp));

                bufp = mungspaces(bufp);

                yoffset = string_to_int(bufp);
        }

        filename = mungspaces(filename);

        if(strcmp(filename, lastfilename))
        {
                if(tempbitmap)
                        destroy_bitmap(tempbitmap);

                tempbitmap = nh_load_bitmap(filename);

                if(!tempbitmap)
                {
                    if(DEBUG)
                    {
                        failures++;
                        printf("ERROR: can't load %s", filename);
                    }
                        sprintf(lastfilename, "");
                        return errorbmp;
                }

                strcpy(lastfilename, filename);
                if(DEBUG)
                        cache_misses++;
        }
        else if (DEBUG)
                cache_hits++;

        blit(tempbitmap, tile, 0, yoffset, 0, 0, TILESZ, TILESZ);

        return(tile);
}

void vga_Init(void)
{
        char filename[60];
        int i;

        FILE *fp;
        char            *buf;
        char            *bufp;
        uchar   translate[MAXPCHARS];
        int   len;
        BITMAP *palbmp;

        hallu_counter = rn2(360);

     windowprocs.win_cliparound = vga_cliparound;

     if(tiles_loaded) { /* almost verbatim from Slash'EM */
        /*
         * Seems we need this, since we can't detect our current video state
         * Otherwise,  things will crash if we shell out (to text-mode)
         * then return without fixing the videomode
         */
        set_gfx_mode(video_mode, X_RES, Y_RES, 0, 0);
        return;
     }


        if ((fp = fopenp("defaults.alg", "r")) != (FILE *)0) {
        while(fgets(buf,80,fp))
        {
                if (*buf == '#')
                        continue;

                /* remove trailing whitespace */
                bufp = eos(buf);
                while (--bufp > buf && isspace(*bufp))
                        continue;

                if (bufp <= buf)
                        continue;               /* skip all-blank lines */
                else
                        *(bufp + 1) = '\0';     /* terminate line */

                /* find the '=' or ':' */
                bufp = index(buf, '=');
                if (!bufp)
                        continue;

                /* skip  whitespace between '=' and value */
                do { ++bufp; } while (isspace(*bufp));

                if(!strncmpi(buf, "videomode", 9)) {
                        if(!strncmpi(bufp, "vesa1", 5))
                                video_mode = GFX_VESA1;
                        else if(!strncmpi(bufp, "vesa2l", 6))
                                video_mode = GFX_VESA2L;
                        else if(!strncmpi(bufp, "vesa2b", 6))
                                video_mode = GFX_VESA2B;
                        else if(!strncmpi(bufp, "vesa3", 5))
                                video_mode = GFX_VESA3;
                        else if(!strncmpi(bufp, "vbeaf", 5))
                                video_mode = GFX_VBEAF;
                } else if(!strncmpi(buf, "hud", 3)) {
                        if(!strncmpi(bufp, "equip", 5))
                                hud_setting = 1;
                        else if(!strncmpi(bufp, "map", 3))
                                hud_setting = 2;
                        else if(!strncmpi(bufp, "combo", 5))
                                hud_setting = 3;
                } else if(!strncmpi(buf, "barstyle", 8)) {
                        if(!strncmpi(bufp, "fancy", 5))
                                fancy_meters = 1;
                        else 
                                fancy_meters = 0;
                } else if(!strncmpi(buf, "width", 5)) {
                        X_RES = string_to_int(bufp);   
                } else if(!strncmpi(buf, "height", 6)) {
                        Y_RES = string_to_int(bufp);
                } else if(!strncmpi(buf, "colordepth", 10)) {
                        COLORDEPTH = string_to_int(bufp);
                } else if(!strncmpi(buf, "text", 4)) {
                        ATTRIB_VGA_NORMAL = string_to_int(bufp);
                } else if(!strncmpi(buf, "hilite", 6)) {
                        ATTRIB_VGA_INTENSE = string_to_int(bufp);
                } else if(!strncmpi(buf, "status", 6)) {
                        ATTRIB_STATUS = string_to_int(bufp);
                } else if(!strncmpi(buf, "lockscroll", 10)) {
                        scroll_lim = string_to_int(bufp);
                } else if(!strncmpi(buf, "smoothing", 9)) {
                        smoothing = string_to_int(bufp);
                } else if(!strncmpi(buf, "fxdelay", 7)) {
                        fx_delay = string_to_int(bufp);
                } else if(!strncmpi(buf, "debug", 5)) {
                        DEBUG = string_to_int(bufp);
                } else if(!strncmpi(buf, "gamma", 5)) {
                        allegro_gamma = string_to_int(bufp);
                } else if(!strncmpi(buf, "fontscalea", 10)) {
                        fonts_top = string_to_int(bufp);
                } else if(!strncmpi(buf, "fontscaleb", 10)) {
                        fonts_bot = string_to_int(bufp);
                }


                if(X_RES < 640)
                        error("minimum width is 640.");
                if(COLORDEPTH < 15)
                        error("minimum color depth is 15.");
                if(smoothing > 2)
                        smoothing = 2;

                attrib_gr_normal    = ATTRIB_VGA_NORMAL;
                attrib_gr_intense   = ATTRIB_VGA_INTENSE;
        }
        fclose(fp);
        }
        set_color_depth(COLORDEPTH);

        if(set_gfx_mode(video_mode, X_RES, Y_RES, 0, 0) < 0)
                error("could not initialize %dx%dx%d video mode.",
                        X_RES, Y_RES, COLORDEPTH);

        /* font = load_font("anethack.fnt"); */

        CO = co_num();
        LI = Y_RES/FONTY;

        Y_HEIGHT = (Y_RES - 4*FONTY);


     {  
        BITMAP *titlebmp;
        int x, y;
        int bottom_of_title;

        clear(screen);

        sprintf(filename, "%stitlebg%s", TILEDIR, EXT);
        titlebmp=nh_load_bitmap(filename);

        for(x = 0; x < X_RES; x += titlebmp->w)
                for(y = 0; y < Y_RES; y += titlebmp->h)
                        blit(titlebmp, screen, 0, 0, x, y, 
                             titlebmp->w, titlebmp->h);

        background=create_bitmap(X_RES, Y_HEIGHT);
        for(x = 0; x < X_RES; x += titlebmp->w)
                for(y = 0; y < Y_HEIGHT; y += titlebmp->h)
                        blit(titlebmp, background, 0, 0, x, y, 
                             titlebmp->w, titlebmp->h);

        destroy_bitmap(titlebmp);

        sprintf(filename, "%stitle%s", TILEDIR, EXT);
        titlebmp=nh_load_bitmap(filename);

        masked_blit(titlebmp, screen, 0, 0, (X_RES-titlebmp->w)/2, 
                    (Y_RES-titlebmp->h)/4, titlebmp->w, titlebmp->h);

        bottom_of_title = (Y_RES-titlebmp->h)/4 + titlebmp->h;

        destroy_bitmap(titlebmp);
                   
        text_mode(-2);
        textout_centre(screen, font, mungspaces(COPYRIGHT_BANNER_A), 
                X_RES/2, bottom_of_title + FONTY*2, makecol(0,0,0));
        textout_centre(screen, font, mungspaces(COPYRIGHT_BANNER_B),
                X_RES/2, bottom_of_title + FONTY*3, makecol(0,0,0));
        textout_centre(screen, font, mungspaces(COPYRIGHT_BANNER_C),
                X_RES/2, bottom_of_title + FONTY*4, makecol(0,0,0));
        textout_centre(screen, font, mungspaces(COPYRIGHT_BANNER_D),
                X_RES/2, bottom_of_title + FONTY*5, makecol(0,0,192));

        sprintf(filename, "%scredits", TILEDIR);
        if ((fp = fopenp(filename, "r")) != (FILE *)0) {
                int c=0;
                while(fgets(buf,80,fp) && c<3)
                {
                    textout_centre(screen, font, mungspaces(buf),
                        X_RES/2, bottom_of_title + FONTY*(6+c),
                        makecol(0,0,192));
                    c++;
                }
                fclose(fp);
        }

        text_mode(2);


        sprintf(filename, "%spal%s", TILEDIR, EXT);
        palbmp=load_bitmap(filename, loadpal);
        for(i=0; i < 16; i++)
        {
                colorpal[i] = getpixel(palbmp, 0, i);
        }
        destroy_bitmap(palbmp);

                     
        rect(screen, 0, Y_RES-TILESZ*2, X_RES-1, (Y_RES-TILESZ)-1, 
                colorpal[CLR_WHITE]);

        subscreen = create_bitmap(80*TILESZ, 23*TILESZ);
        under_cursor = create_bitmap(TILESZ, TILESZ);
        statuebuf = create_bitmap(TILESZ, TILESZ);

        /* Thanks to Warren Cheung (SP?) for pointing out that this used
           the same size as subscreen instead of the proper one */
        minimap = create_bitmap(80, 24);

        clear(subscreen);
        clear(minimap);

        sprintf(filename, "%scursor%s", TILEDIR, EXT);
        cursorbmp = nh_load_bitmap (filename); 
        ovcursor = create_bitmap(X_RES/80, Y_HEIGHT/23);
        stretch_blit (cursorbmp, ovcursor, 0, 0, TILESZ, TILESZ,
                                           0, 0, X_RES/80, Y_HEIGHT/23);

        sprintf(filename, "%serror%s", TILEDIR, EXT);
        errorbmp = nh_load_bitmap (filename);

        sprintf(filename, "%sindex", TILEDIR);

        if ((fp = fopenp(filename, "r")) == (FILE *)0)
        {
                error("could not open tiles/index!");
                return;
        }

        i = 0;

        while(fgets(buf,120,fp) && (i<NUMBER_OF_TILES))
        {
                if (*buf == '#')
                        continue;

                bufp = eos(buf);
                while (--bufp > buf && isspace(*bufp))
                        continue;

                if (bufp <= buf)
                        continue;               /* skip all-blank lines */
                else
                        *(bufp + 1) = '\0';     /* terminate line */

                /* find the '=' or ':' */
                bufp = index(buf, ':');
                if (!bufp)
                        error("invalid entry in index!");

                bufp++; /* we only want what's after the ':' */

                /* skip  whitespace between '=' and value */
                do { ++bufp; } while (isspace(*bufp));

                bufp = mungspaces(bufp);

                sprintf(filename, "%s%s", TILEDIR, bufp);

                tilecache[i] = load_tile(filename);

                inc_progress_meter();
                i++;
        }

        fclose(fp);

        if(DEBUG)
        {
            text_mode(-2);

            textprintf_centre(screen, font, X_RES/2, 
                           bottom_of_title + FONTY*8, 0,
                          "Cache hits: %d, Cache misses: %d, Errors: %d", 
                           cache_hits, cache_misses, failures);

            getch();
        }

        text_mode(2);

        for(i=0; i < NUM_SUBSTITUTES; i++)
        {
                sprintf(filename, "%s%s", TILEDIR, substnames[i]);
                substitutes[i] = load_tile(filename);

                if(!substitutes[i])
                        substitutes[i] = errorbmp; 

                inc_progress_meter();
        }

        destroy_bitmap(tempbitmap);

        for(i = 0; i < 10; i++)
        {
                sprintf(filename, "%s%s%s%s", TILEDIR, "spfx\\", 
                                              enames[i], EXT);
                explosions[i] = nh_load_bitmap (filename);
                inc_progress_meter();
        }

        for(i = 0; i < NUM_AURAS; i++)
        {
                BITMAP *animation;
                int j;

                sprintf(filename, "%s%s%s%s", TILEDIR, "spfx\\", 
                                              anames[i], EXT);
        
                animation = nh_load_bitmap (filename);

                for(j = 0; j < 28; j++)
                {
                        auras[i][j] = create_bitmap(64,64);
                        blit(animation, auras[i][j], 0, j*64, 0, 0, 64, 64);
                        inc_progress_meter();
                }

                destroy_bitmap(animation);
        }

        sprintf(filename, "%s%s%s", TILEDIR, "32on", EXT);
        hudwidgets[ON32] = nh_load_bitmap(filename);

        sprintf(filename, "%s%s%s", TILEDIR, "32off", EXT);
        hudwidgets[OFF32] = nh_load_bitmap(filename);

        sprintf(filename, "%s%s%s", TILEDIR, "16on", EXT);
        hudwidgets[ON16] = nh_load_bitmap(filename);

        sprintf(filename, "%s%s%s", TILEDIR, "16off", EXT);
        hudwidgets[OFF16] = nh_load_bitmap(filename);

        {
                BITMAP *wbmp;
                sprintf(filename, "%s%s%s", TILEDIR, "map", EXT);
                wbmp = load_bitmap(filename, loadpal);

                mapwidgets[0] = create_bitmap(5,5);
                blit(wbmp, mapwidgets[0], 0, 0, 0, 0, 5, 5);

                mapwidgets[1] = create_bitmap(5,5);
                blit(wbmp, mapwidgets[1], 5, 0, 0, 0, 5, 5);

                mapwidgets[2] = create_bitmap(5,5);
                blit(wbmp, mapwidgets[2], 5, 5, 0, 0, 5, 5);

                destroy_bitmap(wbmp);
        }

        sprintf(filename, "%s%s%s", TILEDIR, "petmark", EXT);
        pet_mark = nh_load_bitmap(filename);

        tiles_loaded = 1;
     }


     windowprocs.win_cliparound = vga_cliparound;
     iflags.tile_view = TRUE;
     iflags.over_view = FALSE;
     iflags.grmode = 1;
     g_attribute = attrib_gr_normal;
     vga_clear_screen(0);

}



