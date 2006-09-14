#include "anethack.h"

       int NEARDATA allegro_gamma = 0;
       int NEARDATA video_mode   = GFX_AUTODETECT;
       int NEARDATA smoothing    = 0;           /* slightly smoother scrolling */
       int NEARDATA hud_setting  = 0;           /* HUD status */                              
       int NEARDATA fx_delay     = 1;           /* vsyncs per animation frame */              
       int NEARDATA COLORDEPTH = 16;            /* color depth 15-32 */                       
       int NEARDATA X_RES = 640;                /* X resolution min 640 */                    
       int NEARDATA Y_RES = 480;                /* Y resolution min 400 */                    
       int NEARDATA Y_HEIGHT = 480;             /* viewport sixe, automatically set */        
       int NEARDATA ATTRIB_VGA_NORMAL = CLR_CYAN;                                             
       int NEARDATA ATTRIB_VGA_INTENSE = CLR_BRIGHT_MAGENTA;                                  
       int NEARDATA ATTRIB_STATUS = CLR_BRIGHT_BLUE;                                          
       int NEARDATA scroll_lim = 0;   /* how many pixels to wait before a scroll*/
       int NEARDATA need_update  = 0;           /* screen-update code flag */
       int NEARDATA no_update    = 0;
       int NEARDATA did_update   = 0;           /* cursor-drawing code flag */
       int NEARDATA tiles_loaded = 0;           /* initialization flag */
       int NEARDATA player_dead  = 0;           /* darken the screen if true */ 
       int NEARDATA fancy_meters = 1;
       int NEARDATA faded_out    = 0;
       int NEARDATA hallu_counter;
       int NEARDATA fonts_top = 1;
       int NEARDATA fonts_bot = 1;

void allegdec_init()
{
    return;
}
