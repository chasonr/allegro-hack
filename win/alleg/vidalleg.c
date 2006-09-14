/*   SCCS Id: @(#)vidalleg.c   3.3 - 1.   96/02/16                */
/*   Copyright (c) NetHack PC Development Team 1995                 */
/*   NetHack may be freely redistributed.  See license for details. */
/*   AllegroHack (c) Kelly Youngblood 2000 */
/*   AllegroHack is licensed on the same terms as nethack, again,
        see license for details. */
/*
 * vidalleg.c - Video using Allegro library
 */
#include "anethack.h"

STATIC_VAR struct map_struct {
        int glyph;
        int ch;
        int attr;
}  map[ROWNO][COLNO];        /* track the glyphs */

# define vga_clearmap() { int x,y; for (y=0; y < ROWNO; ++y) \
        for (x=0; x < COLNO; ++x) { map[y][x].glyph = cmap_to_glyph(S_stone); \
        map[y][x].ch = S_stone; map[y][x].attr = 0;} }
# define TOP_MAP_ROW 1

int
vga_detect()
{
        return(1);
}

void
vga_backsp()
{
        int col,row;

        col = curcol;                 /* Character cell row and column */
        row = currow;

        if (col > 0) col = col-1;
        vga_gotoloc(col,row);
        vga_xputc(' ',colorpal[g_attribute]);

        vga_gotoloc(col,row);
}


void
vga_clear_screen(colour)
int colour;
{
        if(!faded_out)
        clear_to_color(screen, colour);

        clear_to_color(subscreen, colour);
        clear_to_color(minimap, 0);

        if (iflags.tile_view) vga_clearmap();
        vga_gotoloc(0,0);        /* is this needed? */
}

void
vga_cl_end(col,row)        /* clear to end of line */
int col,row;
{
        int count;

        /*
         * This is being done via character writes.
         * This should perhaps be optimized for speed by using VGA write
         * mode 2 methods as did clear_screen()
         */
        for (count = col; count < (CO-1); ++count) {
                vga_WriteChar(' ',count,row,BACKGROUND_VGA_COLOR);
        }
}

void
vga_cl_eos(cy)        /* clear to end of screen */
int cy;
{
        int count;

        if(faded_out)
            return;

        cl_end();
        while(cy <= LI-2) {
                for (count = 0; count < (CO-1); ++count) {
                        vga_WriteChar(' ',count,cy,
                                BACKGROUND_VGA_COLOR);
                }
                cy++;
        }
}

void
vga_tty_end_screen()
{
/*        vga_clear_screen(BACKGROUND_VGA_COLOR); */
          set_gfx_mode(GFX_TEXT,80,25,0,0); 
}

void
vga_get_scr_size()
{
        CO = co_num();
        LI = Y_RES/FONTY;
}

void
vga_tty_startup(wid, hgt)
    int *wid, *hgt;
{
        CO = co_num();
        LI = Y_RES/FONTY;

        *wid = CO;
        *hgt = LI;

        clipx = 0;
        clipxmax = CO - 1;

        attrib_gr_normal    = ATTRIB_VGA_NORMAL;
        attrib_gr_intense   = ATTRIB_VGA_INTENSE;
        g_attribute         = attrib_gr_normal; /* Give it a starting value */
}

/*
 * Screen output routines (these are heavily used).
 *
 * These are the 3 routines used to place information on the screen
 * in the VGA PC tty port of NetHack.  These are the routines
 * that get called by the general interface routines in video.c.
 *
 * vga_xputs -Writes a c null terminated string at the current location.
 *
 * vga_xputc -Writes a single character at the current location. Since
 *            various places in the code assume that control characters
 *            can be used to control, we are forced to interpret some of
 *            the more common ones, in order to keep things looking correct.
 *
 * vga_xputg -This routine is used to display a graphical representation of a
 *            NetHack glyph (a tile) at the current location.  For more
 *            information on NetHack glyphs refer to the comments in
 *            include/display.h.
 *
 */

#if 0
void
vga_text(s,x,y,color)
char* s;
int x,y;
long color;
{
        static BITMAP *textbuf;

        if(fonts_top == fonts_bot == 1)
        {
            vga_text_noscale(s,x,y,color);
            return;
        }

        textbuf = create_bitmap(strlen(s)*FONTX, FONTY);

        clear_to_color(textbuf, 0);
        textout(textbuf, font, s, 0, 0, color);

        f_stretch_sprite(screen, textbuf, (x*fonts_top)/fonts_bot, y, 
                (textbuf->w*fonts_top)/fonts_bot, FONTY);

        destroy_bitmap(textbuf);
}
#endif

void
vga_xputs(s,col,row)
const char *s;
int col,row;
{
        int x,y;

        x = min(col,(CO-1));   /* min() used protection from callers */
        y = min(row,(LI-1));         

        if (s != (char *)0) {
                vga_text(s, x*FONTX, y*FONTY, colorpal[g_attribute]);
        }
}

void
vga_xputc(ch,attr)        /* write out character (and attribute) */
char ch;
int attr;
{
        int col,row;
#if 0
        char cmd2[60];

        if(ch == '\n')
                sprintf(cmd2, "echo ~~~ >> log");
        else
                sprintf(cmd2, "echo %c >> log", ch);

        system(cmd2);
#endif
        col = curcol;
        row = currow;

        CO = co_num();
        LI = Y_RES/FONTY;

        switch(ch) {
            case '\n':        
                        col = 0;
                        ++row;
                        break;
            default:
                        vga_WriteChar((unsigned char)ch,col,row,attr);
                        if (col < (CO -1 )) ++col;
                        break;
        } /* end switch */
        vga_gotoloc(col,row);

        need_update = 2;
}

inline int getmalign(mtmp)
struct monst *mtmp;
{
        int alignment;

        if (mtmp->ispriest || mtmp->data == &mons[PM_ALIGNED_PRIEST]
                        || mtmp->data == &mons[PM_ANGEL])
                return(EPRI(mtmp)->shralign);
        else
                alignment = mtmp->data->maligntyp;

        alignment = (alignment > 0) ? A_LAWFUL :
                    (alignment < 0) ? A_CHAOTIC : A_NEUTRAL;

        return alignment;
}

BITMAP*
subst_mon(pm, fem, lev, a)
int pm, fem, lev, a;
{
        int v = 0;
        BITMAP *ptr;

        switch(pm)
        {                                             
                case PM_ALIGNED_PRIEST:
                case PM_PRIEST:
                case PM_PRIESTESS:
                        v = fem ? -PM_PRIESTESS: -PM_PRIEST;
                        switch(a) {                             
                                case A_LAWFUL:                  
                                        v = fem ? SUB_PLF : SUB_PLM; break;
                                case A_NEUTRAL:                 
                                        v = fem ? SUB_PNF : SUB_PNM; break;
                                case A_CHAOTIC:                 
                                        v = fem ? SUB_PCF : SUB_PCM; break;
                        }                                       
                        break;
                case PM_ARCHEOLOGIST:   if(fem) v = SUB_ARCF; break;
                case PM_BARBARIAN:      if(fem) v = SUB_BARF; break;
                case PM_HEALER:         if(fem) v = SUB_HEAF; break;
                case PM_KNIGHT:         if(fem) v = SUB_KNIF; break;
                case PM_MONK:           if(fem) v = SUB_MONF; break;
                case PM_RANGER:         if(fem) v = SUB_RANF; break;
                case PM_ROGUE:          if(fem) v = SUB_ROGF; break;
                case PM_SAMURAI:        if(fem) v = SUB_SAMF; break;
                case PM_TOURIST:        if(fem) v = SUB_TOUF; break;
                case PM_WIZARD:         if(fem) v = SUB_WIZF; break;
                case PM_VALKYRIE:       if(!fem) v = -PM_KNIGHT; break;
                default: break;
        }
        if(v > 0 && substitutes[v] != errorbmp)
                ptr = substitutes[v];
        else
        {  
            if(v < 0)
                pm = -v;

                ptr = tilecache[glyph2tile[pm]];
        }
        return ptr;
}

BITMAP*
getptile(role_pm, race_pm, female, al)
int role_pm, race_pm, female;
aligntyp al;
{
        if(role_pm == PM_WIZARD && race_pm == PM_GNOME && !female)
                return(tilecache[glyph2tile[PM_GNOMISH_WIZARD]]);
        return (subst_mon(role_pm, female, 1, al));
}


BITMAP*
subst_obj(otmp, glyph, override_halluc)
struct obj* otmp;
register int glyph;
boolean override_halluc;
{
        register int oglyph = obj_to_glyph(otmp);
        int w = 0;
        BITMAP *ptr;

        if ((oglyph != glyph) && !override_halluc)
            return glyph2bitmap(glyph);

        /* the above check catches hallucination as well as 
         * not-really-there objects like thrown objects */

        if (Hallucination && override_halluc)
                glyph = ((otmp)->otyp == CORPSE ?
                    (int) (otmp)->corpsenm + GLYPH_BODY_OFF :
                    (int) (otmp)->otyp + GLYPH_OBJ_OFF);

        if(otmp->oartifact)
            switch(otmp->oartifact)
            {                               
                case ART_EXCALIBUR:     w = SUB_EXCALIBUR;     break;
                case ART_VORPAL_BLADE:  w = SUB_VORPAL_BLADE;  break;
                case ART_GRAYSWANDIR:   w = SUB_GRAYSWANDIR;   break;
                case ART_MJOLLNIR:      w = SUB_MJOLLNIR;      break;
                case ART_FROST_BRAND:   w = SUB_FROST_BRAND;   break;
                case ART_FIRE_BRAND:    w = SUB_FIRE_BRAND;    break;
                case ART_SUNSWORD:      w = SUB_SUNSWORD;      break;

                case ART_ORB_OF_DETECTION:
                                        w = SUB_ARC_ART; break;
                case ART_HEART_OF_AHRIMAN:
                                        w = SUB_BAR_ART; break;
                case ART_SCEPTRE_OF_MIGHT:
                                        w = SUB_CAV_ART; break;
                case ART_STAFF_OF_AESCULAPIUS:
                                        w = SUB_HEA_ART; break;
                case ART_MAGIC_MIRROR_OF_MERLIN:
                                        w = SUB_KNI_ART; break;
                case ART_EYES_OF_THE_OVERWORLD:
                                        w = SUB_MON_ART; break;
                case ART_MITRE_OF_HOLINESS:
                                        w = SUB_PRI_ART; break;
                case ART_LONGBOW_OF_DIANA:
                                        w = SUB_RAN_ART; break;
                case ART_MASTER_KEY_OF_THIEVERY:
                                        w = SUB_ROG_ART; break;
                case ART_YENDORIAN_EXPRESS_CARD:
                                        w = SUB_TOU_ART; break;
                case ART_ORB_OF_FATE:
                                        w = SUB_VAL_ART; break;
                case ART_EYE_OF_THE_AETHIOPICA:
                                        w = SUB_WIZ_ART; break;
                default: break;
            }

        if(otmp->otyp == STATUE)
        {
                destroy_bitmap(statuebuf);
                statuebuf=greyscale(glyph2bitmap(otmp->corpsenm));
                ptr = statuebuf;
        }
        else if(otmp->otyp == CORPSE)
        {
                destroy_bitmap(statuebuf);
                statuebuf = tint_sprite(glyph2bitmap(glyph), 
                                colorpal[(int)mons[otmp->corpsenm].mcolor]);
                ptr = statuebuf;
        }
        else
        {
                if(w && (substitutes[w] != errorbmp))
                        ptr = substitutes[w];
                else
                        ptr = glyph2bitmap(glyph);
        }
        return ptr;
}

BITMAP*
sub_altar(a)
int a;
{
        switch(a) {
                case A_LAWFUL: 
                        return(substitutes[SUB_ALTARL]);       
                case A_NEUTRAL:
                        return(substitutes[SUB_ALTARN]);
                case A_CHAOTIC:
                        return(substitutes[SUB_ALTARC]);
                default:
                        return(substitutes[SUB_ALTARM]);
        }
}

void
rogue_xputg(x,y,ch,attr)
int x,y;
char ch;
int attr;
{
        BITMAP *smallchar;
        char buf[2];

        smallchar = create_bitmap(FONTX, FONTY);
        buf[0] = ch;
        buf[1] = 0;

        textout(smallchar, font, buf, 0, 0, colorpal[attr]);

        f_stretch_blit(smallchar, subscreen, 0, 0, FONTX, FONTY,
                        x, y, TILESZ, TILESZ);

        destroy_bitmap(smallchar);
}


void
vga_xputg(glyphnum,ch)  /* Place tile represent. a glyph at current location */
int glyphnum;
int ch;
{
        int col,row;
        int attr;
        int glyph2num;
        int mapx, mapy;
        int invisi = 0;
        register struct trap *trap;
        int v = 0;
        BITMAP *f_tile = tilecache[glyph2tile[glyphnum]];
        BITMAP *b_tile;
        struct obj *otmp;

        row = currow;
        col = curcol;
        if ((col < 0 || col >= COLNO) ||
            (row < TOP_MAP_ROW || row >= (ROWNO + TOP_MAP_ROW))) return;

        map[row - TOP_MAP_ROW][col].glyph = glyphnum;
        map[row - TOP_MAP_ROW][col].ch = ch;
        attr = g_attribute;
        map[row - TOP_MAP_ROW][col].attr = attr;

        mapx = col+1;
        mapy = row-1;

        if(ch == ' ')
                putpixel(minimap, mapx, mapy, 0);
        else if(glyphnum == cmap_to_glyph(S_room))
                putpixel(minimap, mapx, mapy, colorpal[CLR_BLACK]);
        else
                putpixel(minimap, mapx, mapy, colorpal[attr]);


        if (Is_rogue_level(&u.uz))
        {
                rogue_xputg(col*TILESZ, row*TILESZ, ch, attr);
                goto finished;
        } 

        if ((trap = t_at(mapx,mapy)) != 0 && trap->tseen && 
            !covers_traps(mapx,mapy))
                glyph2num = trap_to_glyph(trap);
        else
                glyph2num = back_to_glyph(mapx,mapy);

        if(glyph2num == cmap_to_glyph(S_altar) &&
          !(Is_astralevel(&u.uz) || Is_sanctum(&u.uz)))
        {
                b_tile = 
sub_altar((aligntyp)Amask2align(levl[mapx][mapy].altarmask & ~AM_SHRINE));
        } 
        else 
                b_tile = tilecache[glyph2tile[glyph2num]];

        blit(b_tile, subscreen, 0, 0, 
                col*TILESZ, row*TILESZ, TILESZ, TILESZ);       

        if(glyphnum == glyph2num)
                goto finished;

        if(glyph_to_mon(glyphnum) == NO_GLYPH)
         { /* do nothing */ }
        else /* (glyphnum < NUMBER_OF_MONS) */
        {
                struct monst* mtmp = level.monsters[mapx][mapy];

                if(mapx == u.ux && mapy == u.uy && !u.usteed && 
                   (Blind || !Invisible))
                          f_tile = getutile();
                else if(mtmp)
                        f_tile = subst_mon(glyph_to_mon(glyphnum), 
                                           mtmp->female, 
                                           mtmp->m_lev, getmalign(mtmp));

                if(mapx == u.ux && mapy == u.uy) {
                   if(Invis && !Blind)
                        invisi = 1;
                } else if(mtmp->minvis && See_invisible)
                        invisi = 1;

                if(cansee(mapx,mapy) && !covers_objects(mapx,mapy) &&  
                        (otmp = vobj_at(mapx,mapy)))                   
                {   
                    draw_sprite(subscreen, subst_obj(otmp, 
                        obj_to_glyph(otmp), FALSE),
                                    col*TILESZ, row*TILESZ);           
                }                                                      
        }

        if(f_tile == tilecache[glyph2tile[PM_ALIGNED_PRIEST]])
                f_tile = tilecache[glyph2tile[PM_PRIEST]];

        if(glyph_to_obj(glyphnum) != NO_GLYPH)
        {
                otmp = vobj_at(mapx,mapy);

                if(!otmp) goto default_style;

                f_tile = subst_obj(otmp, glyphnum, FALSE);
        }

        if(invisi)
        {
            set_trans_blender(255, 255, 255, 128);
            draw_trans_sprite(subscreen, f_tile, col*TILESZ, row*TILESZ);       
        }
        else
        {
default_style:
            draw_sprite(subscreen, f_tile, col*TILESZ, row*TILESZ);       
        }
finished:
        if(u.uspellprot && mapx == u.ux && mapy == u.uy)
        {
                drawing_mode(DRAW_MODE_TRANS, screen, 0, 0);
                set_trans_blender(0,0,0,u.uspellprot*20);
                circlefill(subscreen, col*TILESZ+16, row*TILESZ+16, 
                           15, makecol(255,255,0));
                drawing_mode(DRAW_MODE_SOLID, screen, 0, 0);
        }

        if(glyph_is_pet(glyphnum) && iflags.hilite_pet)
        {
                set_trans_blender(0,0,0,192);
                draw_trans_sprite(subscreen, pet_mark, col*TILESZ, row*TILESZ);
        }

        if (col < (CO - 1 )) ++col;
        vga_gotoloc(col,row);

        need_update = 1;
}                      

/*
 * Cursor location manipulation, and location information fetching
 * routines.
 * These include:
 *
 * vga_gotoloc(x,y)     - Moves the "cursor" on screen to the specified x
 *                         and y character cell location.  This routine
 *                       determines the location where screen writes
 *                       will occur next, it does not change the location
 *                       of the player on the NetHack level.
 */
 
void
vga_gotoloc(col,row)
int col,row;
{
        curcol = min(col,CO - 1); /* protection from callers */
        currow = min(row,LI - 1);
}

void
vga_cliparound(x, y)
int x, y;
{
        extern boolean restoring;
        static int oldtx = 0;
        static int oldty = 0;
        int oldx = clipwinx;
        int oldy = clipwiny;

        int finalx, finaly;
        int minx, miny, maxx, maxy;

        if(scroll_lim)
        {
            if(abs(oldtx-x)<scroll_lim)
                x = oldtx;
            else
                oldtx = x;

            if(abs(oldty-y)<scroll_lim)
                y = oldty;
            else
                oldty = y;
       }

        if(In_sokoban(&u.uz))
        {
                switch(u.uz.dlevel)
                {
                        case 1: minx = 26*TILESZ; miny = 4*TILESZ;
                                maxx = 52*TILESZ; maxy = 22*TILESZ;
                                break;                                   
                        case 2: minx = 30*TILESZ; miny = 6*TILESZ;
                                maxx = 50*TILESZ; maxy = 19*TILESZ;
                                break;                                   
                        case 3: minx = 24*TILESZ; miny = 6*TILESZ;
                                maxx = 53*TILESZ; maxy = 20*TILESZ;
                                break;                                   
                        case 4: minx = 32*TILESZ; miny = 6*TILESZ;
                                maxx = 47*TILESZ; maxy = 19*TILESZ;
                                break;
                }
        }
        else if(In_V_tower(&u.uz))
        {
                minx = 16*TILESZ;
                miny = 6*TILESZ;

                if(u.uz.dlevel == 3)
                { maxx = 35*TILESZ; maxy = 19*TILESZ; }
                else
                { maxx = 31*TILESZ; maxy = 17*TILESZ; }
        }
        else
        {
                minx = 0;               miny = TILESZ;
                maxx = 80*TILESZ;       maxy = 22*TILESZ;
        }

        finalx = (x*TILESZ - X_RES/2) - TILESZ/2;
        finaly = ((y+1)*TILESZ - Y_HEIGHT/2) + TILESZ/2;

        if((maxx - minx) < X_RES)
        {                       
                finalx = ((minx+maxx) - X_RES)/2;
        }
        else
        {
                if(finalx < minx)
                        finalx = minx;
                if(finalx > (maxx - X_RES))
                        finalx = maxx - X_RES;
        }

        if((maxy - miny) < Y_HEIGHT)
        {
                finaly = ((miny+maxy) - Y_HEIGHT)/2;
        }
        else
        {
                if(finaly < miny)
                        finaly = miny;
                if(finaly > (maxy - Y_HEIGHT))
                        finaly = maxy - Y_HEIGHT;
        }

        if( (finalx != oldx) || (finaly != oldy) ) {
            if (!restoring)
            {
                if(smoothing == 2) 
                {
                        clipwinx = (oldx*3+finalx)/4;
                        clipwiny = (oldy*3+finaly)/4;
                        need_update = 1;             
                        vga_redrawmap(0);            
                }

                if(smoothing)
                {
                        clipwinx = (oldx+finalx)/2;
                        clipwiny = (oldy+finaly)/2;
                        need_update = 1;           
                        vga_redrawmap(0);          
                }

                if(smoothing == 2) 
                {
                        clipwinx = (oldx+finalx*3)/4;
                        clipwiny = (oldy+finaly*3)/4;
                        need_update = 0;             
                        vga_redrawmap(0);            
                }
                clipwinx = finalx;
                clipwiny = finaly;
                need_update = 1;
                vga_redrawmap(1);
            }
        } 
}

void vga_overview(on)
boolean on;
{
        if (on) {
                if(iflags.over_view)
                        return;
                iflags.over_view = TRUE;
        } else {
                if(!iflags.over_view)
                        return;
                iflags.over_view = FALSE;
        }
        need_update = 1;

        vga_redrawmap(1);
}

void
blit_by_scanline(source, dest, sourcex, sourcey, destx, desty, xdim, ydim)
BITMAP *source;
BITMAP *dest;
int sourcex, sourcey, destx, desty, xdim, ydim;
{
        static int off = 1;
        register int i;

        for(i = off; i < ydim; i+=2)
                blit(source, dest, sourcex, sourcey+i, destx, desty+i, xdim, 1);
/*
                  blit(subscreen, dest, clipwinx, clipwiny,
                             0, yoff, X_RES, Y_HEIGHT);   
*/
        off = !off;

}

void
draw_screen_to(bitmap, yoffa, final)
BITMAP *bitmap;
int yoffa, final;
{
    BITMAP *dest = bitmap;
    int yoff=yoffa;

    if(bitmap == screen)
      if(!(need_update ||(u.uswallow && !iflags.over_view)))
        return;

    if(Hallucination || Stunned || player_dead)
    {
        dest = create_bitmap(X_RES,Y_HEIGHT);
        yoff = 0;
    }
    if(u.uswallow && !iflags.over_view)
    {
        if(!final) goto end;
        rectfill(dest, 0, yoff, X_RES, (Y_RES-48)-1, 0);
        draw_swallowed(dest,u.ux,u.uy);
    }
    else 
    {
        if (iflags.over_view)
        {
             if(final)
                /* don't anti-alias, it's too much of a slowdown */
                stretch_blit(subscreen, dest, 0, 0, 80*TILESZ, 23*TILESZ,
                             0, yoff, X_RES, Y_HEIGHT);
        }
        else
        {
/*                blit(background, dest, 0, 0, 0, yoff, X_RES, Y_HEIGHT); */
                  blit(subscreen, dest, clipwinx, clipwiny,
                             0, yoff, X_RES, Y_HEIGHT);   
        }
        need_update = 0;
        did_update = 1;
    }

            if(Hallucination)
            {

                int r, g, b;

                hallu_counter %= 360;
                hsv_to_rgb(hallu_counter, 1, 1, &r, &g, &b);
                hallu_counter++;

                drawing_mode(DRAW_MODE_TRANS, screen, 0, 0);
                set_trans_blender(0,0,0,96);
                rectfill(dest, 0,yoff, X_RES, yoff+Y_HEIGHT, makecol(r,g,b)); 
                drawing_mode(DRAW_MODE_SOLID, screen, 0, 0);
            }

            if(player_dead)
            {
                drawing_mode(DRAW_MODE_TRANS, dest, 0, 0);
                set_trans_blender(0,0,0,128);
                rectfill(dest, 0,yoff, X_RES, yoff+Y_HEIGHT, 0); 
                drawing_mode(DRAW_MODE_SOLID, dest, 0, 0);
/*                tinted_blit(subscreen, dest, clipwinx, clipwiny,
                            0, yoff, X_RES, Y_HEIGHT, makecol(0,0,0), 128);
*/
            }

            if(Stunned)
            {
                BITMAP *dest2;
                dest2=mosaic(dest,2);
                destroy_bitmap(dest);
                dest=dest2;
            }
end:
            if(dest!=bitmap)
            { 
              if(final) {
              blit(dest, bitmap, 0, 0, 0, yoffa, X_RES, Y_HEIGHT);   
              } else {
              blit_by_scanline(dest, bitmap, 0, 0, 0, yoffa, X_RES, Y_HEIGHT);
              }

              destroy_bitmap(dest);

            } 
}

void
vga_redrawmap(final)
boolean final;
{
    if(hud_setting && final)
        display_HUD();

    if(no_update || faded_out)
        return;

    draw_screen_to(screen,FONTY,final);
}

void
vga_userpan(dir)
int dir;
{
        int i;
        int delta = 10;

        for(i = 0; i < Y_HEIGHT/2; i+=delta)
        {
                switch(dir)
                {
                        case 0: clipwinx-=delta; break;
                        case 1: clipwinx+=delta; break;
                        case 2: clipwiny-=delta; break;
                        case 3: clipwiny+=delta; break;
                }

                if(dir < 2) {                                               
                        if(clipwinx < 0)                                    
                        { clipwinx = 0; i=1000; }                           
                        if(clipwinx > ((80*TILESZ) - X_RES))                
                        { clipwinx = 80*TILESZ - X_RES; i=1000; }           
                } else {                                                    
                        if(Y_HEIGHT >= 21*TILESZ)                           
                        { clipwiny = TILESZ-(Y_HEIGHT-21*TILESZ)/2; return; }
                        else                                                
                        {                                                   
                          if(clipwiny < TILESZ)                               
                          { clipwiny = TILESZ; i=1000; }                      
                          if(clipwiny > ((22*TILESZ) - Y_HEIGHT))             
                          { clipwiny = 22*TILESZ - Y_HEIGHT; i=1000; }        
                        }                       
                }

                need_update = 1;
                vga_redrawmap(0);
                display_HUD();

        }
}

void 
vga_screendump()
{
        BITMAP *buffer = create_bitmap(X_RES,Y_RES);

        blit(screen, buffer, 0, 0, 0, 0, X_RES,Y_RES);

        save_bitmap("nethack.bmp", buffer, 0);
        save_bitmap("nhmap.bmp", subscreen, 0);

        destroy_bitmap(buffer);

        return;
}

/* dummy function for compatibility */
void vga_traditional(on)
boolean on;
{
        return;
}

void vga_refresh()
{
        positionbar();
        vga_redrawmap(0);
        vga_DrawCursor();
}

void vid_refresh()
{
        vga_redrawmap(1);
}

STATIC_OVL void
vga_scrollmap(left)
boolean left;
{
        return;
}

int
string_to_int(buf)
char *buf;
{
        char *bufp;
        int result = 0;

        bufp = buf;
        while (*bufp && (*bufp >= '0') && (*bufp <= '9') )
        {
                result *= 10;
                result += *bufp - '0';
                bufp++;
        }
        return result;
}

/*
 * Open tile files,
 * initialize the SCREEN, switch it to graphics mode,
 * initialize the pointers to the fonts, clear
 * the screen.
 *
 */

#define TOTAL_PROGRESS NUMBER_OF_TILES+NUM_SUBSTITUTES+10+(NUM_AURAS*28)



void inc_progress_meter()
{
        BITMAP *progress_meter = create_bitmap(TOTAL_PROGRESS, TILESZ-2);
        static int i = 0;

        i++;

        clear_to_color(progress_meter, colorpal[CLR_BLUE]);

        rectfill(progress_meter, 0, 0, i, TILESZ-2, colorpal[CLR_GREEN]);

        /* don't anti-alias here */
        stretch_blit(progress_meter, screen, 0, 0, TOTAL_PROGRESS, 
                     TILESZ-2, 1, (Y_RES-TILESZ*2)+1, X_RES-2, TILESZ-2);

        destroy_bitmap(progress_meter);
}

/*
 * This allows grouping of several tasks to be done when
 * switching back to text mode. This is a public (extern) function.
 *
 */
void vga_Finish(void)
{
     int i;
#if 0
     windowprocs.win_cliparound = tty_cliparound;
#endif
     g_attribute = attrib_text_normal;
/* 
     iflags.tile_view = FALSE;

     destroy_bitmap(subscreen);
     destroy_bitmap(cursorbmp);
     destroy_bitmap(errorbmp);
     destroy_bitmap(under_cursor);
     for(i=0; i < NUMBER_OF_TILES; i++)
     {
        destroy_bitmap(tilecache[i]);
     }
*/
/*     allegro_exit(); */
}

/*
 * Write character 'ch', at (x,y) and
 * do it using the colour 'colour'.
 *
 */
void 
vga_WriteChar(chr,col,row,colour)
int chr,col,row,colour;
{
        int actual_colour = colorpal[colour];
        int x,y;
        char buf[2];

        x = min(col,(CO-1));   /* min() used protection from callers */
        y = min(row,(LI-1));         

        buf[0] = chr;
        buf[1] = 0;

        vga_text(buf, x*FONTX, y*FONTY, actual_colour);
}

void 
vga_update_positionbar(posbar)
char *posbar;
{
#if 1
        return;
#else
        char *p = pbar;
        if (posbar) while (*posbar) *p++ = *posbar++;
        *p = 0;
#endif
}

STATIC_OVL void 
positionbar()
{
        return;
}

int oldcursx = -1;
int oldcursy = -1;

void
vga_DrawCursor()
{
        int pixelx, pixely;
        int x,y;

        if(!inmap)
                return;

        x = min(curcol,(CO - 1)); 
        y = min(currow,(LI - 1));

        pixelx = x*TILESZ - clipwinx;
        pixely = y*TILESZ - clipwiny + FONTY;

        if( (oldcursx != x) || (oldcursy != y) )
        {
                if(!did_update)
                {
                        need_update = 1;
                        vga_redrawmap(0);
                }
                did_update = 0;
                oldcursx = x;
                oldcursy = y;
        }

        if(iflags.over_view)
        {
                masked_blit(ovcursor, screen, 0, 0, (x*X_RES)/80, 
                    (y*Y_HEIGHT)/23+FONTY, X_RES/80, Y_HEIGHT/23);
        }
        else
                draw_sprite(screen, cursorbmp, pixelx, pixely);
#if 0
                masked_blit(cursorbmp, screen, 0, 0, pixelx, pixely, 
                            TILESZ, TILESZ);                         
#endif
}

void
vga_HideCursor()
{
        int pixelx, pixely;
        int x,y;

        if(!inmap)
                return;

        x = min(curcol,(CO - 1)); 
        y = min(currow,(LI - 1));

        pixelx = x*TILESZ - clipwinx;
        pixely = y*TILESZ - clipwiny + FONTY;
}

/* vidalleg.c */


