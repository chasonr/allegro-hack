#include "anethack.h"

/* Magenta-Blue-Cyan gradient for energy bars */
long
MBC(n)
int n;
{
        long c;

        if(n >= 512)
                c = makecol(0,255,255);
        else if(n < 256)
                c = makecol(255-n,0,255);
        else
                c = makecol(0, n-256, 255);

        return c;
}

/* Red-Yellow-Green gradient for health bars */
long
RYG(n)
int n;
{
        long c;

        if(n >= 512)
                c = makecol(0,255,0);
        else if(n < 256)
                c = makecol(255,n,0);
        else
                c = makecol(511-n, 255, 0);

        return c;
}

void
drawbars()
{
        int maxx;
        int hmax = max((Upolyd ? u.mhmax : u.uhpmax), 1);
        int emax = max(u.uenmax, 1);
        int hcur = max((Upolyd ? u.mh : u.uhp),0);
        int ecur = max(u.uen, 0);
        BITMAP *healthbar = create_bitmap(hmax, 1);
        BITMAP *energybar = create_bitmap(emax, 1);
        int i;
        long hpfact = 512*hcur;
        long enfact = 512*u.uen;
        int hcolor = RYG(hpfact/(long)hmax);
        int ecolor = MBC(enfact/(long)emax);

        if(hud_setting == 2)
                maxx = X_RES-81;
        else if (hud_setting)
                maxx = X_RES-97;
        else
                maxx = X_RES-1;

        clear(healthbar);
        clear(energybar);

        if(!fancy_meters)
        {
                hline(healthbar, 0, 0, hcur, hcolor);
                hline(energybar, 0, 0, ecur, ecolor);
        } 
        else
        {
            for(i = 0; i < hcur; i++)
                putpixel(healthbar, i, 0, RYG((i*512L)/(long)hmax));

            for(i = 0; i < ecur; i++)
                putpixel(energybar, i, 0, MBC((i*512L)/(long)emax));
        }

        rect(screen, 0, Y_RES-48, maxx, Y_RES-41, hcolor);
        rect(screen, 0, Y_RES-40, maxx, Y_RES-33, ecolor);

        f_stretch_blit(healthbar, screen, 0, 0, hmax, 1,
                                        1, Y_RES-47, maxx-1, 6);
        f_stretch_blit(energybar, screen, 0, 0, emax, 1,
                                        1, Y_RES-39, maxx-1, 6);



        destroy_bitmap(healthbar);
        destroy_bitmap(energybar);
}

void
alleg_stats(s1, s2, row)
const char *s1;
const char *s2;
int row;
{
        int y;
        int end = strlen(s1);
        int end2 = strlen(s2);
        int s2siz = end2*FONTX;
        int maxx;

        if(hud_setting == 2)
                maxx = X_RES-81;
        else if (hud_setting)
                maxx = X_RES-97;
        else
                maxx = X_RES-1;

        if(row) y = Y_RES-FONTY;
        else    y = Y_RES-FONTY*2;

        if(row) drawbars();

        rectfill(screen, 0, y, maxx, y+15, BACKGROUND_VGA_COLOR);

        /* stretch too-long lines to fit screen */
        if(end*FONTX + end2*FONTX + (end2 ? 3*FONTX: 0) > maxx)
        {
            BITMAP *stats2;

            if(end2)
                stats2 = create_bitmap((end+end2+3)*FONTX, FONTY);
            else
                stats2 = create_bitmap(end*FONTX, FONTY);

            clear_to_color(stats2, BACKGROUND_VGA_COLOR);

            textout(stats2, font, s1, 0, 0, colorpal[ATTRIB_STATUS]);

            if(end2)
                textout(stats2, font, s2, (end+3)*FONTX, 0, 
                    colorpal[ATTRIB_STATUS]);

            f_stretch_blit(stats2, screen, 0, 0, 
                        end2 ? (end+end2+3)*FONTX : end*FONTX, FONTY,
                        0, y, maxx, FONTY);

            destroy_bitmap(stats2);
        }
        else
        {

            vga_text_noscale(s2, maxx-s2siz, y, colorpal[ATTRIB_STATUS]); 
            if((!end2) || (s2siz + end*FONTX) < maxx)    
                    vga_text_noscale(s1, 0, y, colorpal[ATTRIB_STATUS]);           
            else
                    end = 0;
                                                                                
            if(row)                                                             
                rectfill(screen, end*FONTX, y, maxx, y+15, BACKGROUND_VGA_COLOR);
            else                                                                
                rectfill(screen, end*FONTX, y, (maxx-s2siz)-1, y+15,            
                         BACKGROUND_VGA_COLOR);
        }
}

#define hud_obj(o)      subst_obj(o, obj_to_glyph(o), TRUE)

#define is_throwwep(o) (is_missile(o) || is_spear(o) || \
                       ((objects[o->otyp].oc_skill == P_KNIFE || \
                        objects[o->otyp].oc_skill == P_DAGGER) && \
                        objects[o->otyp].oc_dir & PIERCE))
                         
void
draw_HUD()
{
        int i=6;

        draw_sprite(screen, hudwidgets[ON32], X_RES-3*TILESZ, Y_RES-48);
        if(uwep)
                draw_sprite(screen, hud_obj(uwep),
                             X_RES-3*TILESZ, Y_RES-48);

        draw_sprite(screen, hudwidgets[ u.twoweap ? ON32 : OFF32], 
                             X_RES-2*TILESZ, Y_RES-48);
        if(uswapwep)
                draw_sprite(screen, hud_obj(uswapwep),
                             X_RES-2*TILESZ, Y_RES-48);
        if(uquiver && (is_throwwep(uquiver) || 
                       ammo_and_launcher(uquiver,uwep)))
                draw_sprite(screen, hudwidgets[ON32], 
                            X_RES-TILESZ, Y_RES-48);
        else
                draw_sprite(screen, hudwidgets[OFF32], 
                            X_RES-TILESZ, Y_RES-48);
        if(uquiver)
                draw_sprite(screen, hud_obj(uquiver),
                             X_RES-TILESZ, Y_RES-48);

        if(uarms)
        {
                draw_sprite(screen, hudwidgets[ON16], X_RES-i*16, Y_RES-16);
                f_stretch_sprite(screen, hud_obj(uarms),
                  X_RES-i*16, Y_RES-16, 16, 16);
        }
        else
                draw_sprite(screen, hudwidgets[OFF16], X_RES-i*16, Y_RES-16);
        i--;
        if(uarm || uskin
#ifdef TOURIST /* this is still a #define! sheesh! */
                || uarmu
#endif
        ) {
                draw_sprite(screen, hudwidgets[ON16], X_RES-i*16, Y_RES-16);
                if(uskin)
                        f_stretch_sprite(screen, hud_obj(uskin),
                          X_RES-i*16, Y_RES-16, 16, 16);             
                else if(uarm)
                        f_stretch_sprite(screen, hud_obj(uarm),
                          X_RES-i*16, Y_RES-16, 16, 16);             
#ifdef TOURIST
                else
                        f_stretch_sprite(screen, hud_obj(uarmu),
                          X_RES-i*16, Y_RES-16, 16, 16);             
#endif
        }
        else
                draw_sprite(screen, hudwidgets[OFF16], X_RES-i*16, Y_RES-16);
        i--;

        if(uarmc)
        {
                draw_sprite(screen, hudwidgets[ON16], X_RES-i*16, Y_RES-16);
                f_stretch_sprite(screen, hud_obj(uarmc),
                  X_RES-i*16, Y_RES-16, 16, 16);
        }
        else
                draw_sprite(screen, hudwidgets[OFF16], X_RES-i*16, Y_RES-16);
        i--;
        if(uarmh)
        {
                draw_sprite(screen, hudwidgets[ON16], X_RES-i*16, Y_RES-16);
                f_stretch_sprite(screen, hud_obj(uarmh),
                  X_RES-i*16, Y_RES-16, 16, 16);
        }
        else
                draw_sprite(screen, hudwidgets[OFF16], X_RES-i*16, Y_RES-16);
        i--;
        if(uarmg)
        {
                draw_sprite(screen, hudwidgets[ON16], X_RES-i*16, Y_RES-16);
                f_stretch_sprite(screen, hud_obj(uarmg),
                  X_RES-i*16, Y_RES-16, 16, 16);
        }
        else
                draw_sprite(screen, hudwidgets[OFF16], X_RES-i*16, Y_RES-16);
        i--;
        if(uarmf)
        {
                draw_sprite(screen, hudwidgets[ON16], X_RES-i*16, Y_RES-16);
                f_stretch_sprite(screen, hud_obj(uarmf),
                  X_RES-i*16, Y_RES-16, 16, 16);
        }
        else
                draw_sprite(screen, hudwidgets[OFF16], X_RES-i*16, Y_RES-16);

        return;
}

void
draw_miniHUD()
{

        draw_sprite(screen, hudwidgets[ON16], X_RES-3*TILESZ, Y_RES-48);
        if(uwep)
                f_stretch_sprite(screen, hud_obj(uwep),
                        X_RES-3*TILESZ, Y_RES-48, 16, 16);

        draw_sprite(screen, hudwidgets[u.twoweap ? ON16 : OFF16], 
                        X_RES-3*TILESZ, Y_RES-32);
        if(uswapwep)
                f_stretch_sprite(screen, hud_obj(uswapwep),
                        X_RES-3*TILESZ, Y_RES-32, 16, 16);

        if(uquiver && (is_throwwep(uquiver) || ammo_and_launcher(uquiver,uwep)))
                draw_sprite(screen, hudwidgets[ON16], 
                        X_RES-3*TILESZ, Y_RES-16);
        else
                draw_sprite(screen, hudwidgets[OFF16], 
                        X_RES-3*TILESZ, Y_RES-16);
        if(uquiver)
                f_stretch_sprite(screen, hud_obj(uquiver),
                        X_RES-3*TILESZ, Y_RES-16, 16, 16);

}


void
maybe_stairs(dmap,x,y,up)
BITMAP *dmap;
int x,y,up;
{
        if(!levl[x][y].seenv)
                return;
        draw_sprite(dmap, mapwidgets[up ? MW_UP : MW_DOWN], x-2, y*2-2);
        return;
}

void
draw_minimap()
{
    BITMAP *dmap = create_bitmap(80,48);

    /* don't anti-alias */
    stretch_blit(minimap, dmap, 0, 0, 80, 24, 0, 0, 80, 48);
    
    draw_sprite(dmap, mapwidgets[MW_U], u.ux-2, u.uy*2-2);

    rect(dmap, clipwinx/TILESZ, (clipwiny/TILESZ)*2-2, 
        (clipwinx+X_RES)/TILESZ, ((clipwiny+Y_HEIGHT)/TILESZ)*2-2, 
        colorpal[CLR_GREEN]);
    rect(dmap, 0, 0, 79, 47, colorpal[CLR_WHITE]);

    if(xdnstair)
        maybe_stairs(dmap,xdnstair,ydnstair,0);
    if(xdnladder)
        maybe_stairs(dmap,xdnstair,ydnstair,0);
    if(sstairs.sx)
        maybe_stairs(dmap,sstairs.sx,sstairs.sy,sstairs.up);
    if(xupstair)
        maybe_stairs(dmap,xupstair,yupstair,1);
    if(xupladder)
        maybe_stairs(dmap,xupladder,yupladder,1);

    blit(dmap, screen, 0, 0, X_RES-80, Y_RES-48, 80, 48);
    destroy_bitmap(dmap);
}

void
display_HUD()
{
        switch(hud_setting)
        {
                case 1: draw_HUD(); break;
                case 2: draw_minimap(); break;
                case 3: draw_minimap();
                        draw_miniHUD(); break;
                default:  break;
        }
}

void
cycleHUD()
{
        hud_setting++;
        if(hud_setting > 3)
                hud_setting = 0;
        rectfill(screen, X_RES-96, Y_RES-48, X_RES-1, Y_RES-1, 0);
        bot();
        display_HUD();
}
