#include "profile.h"
#include "ui.h"

#if defined(BOARD_JC1060P470)

LV_FONT_DECLARE(font_big_128);
LV_FONT_DECLARE(font_big_160);
LV_FONT_DECLARE(font_big_184);
LV_FONT_DECLARE(font_ui_20);
LV_FONT_DECLARE(font_ui_24);
LV_FONT_DECLARE(font_ui_32);
LV_FONT_DECLARE(font_ui_40);
LV_FONT_DECLARE(font_ui_64);
LV_FONT_DECLARE(font_ui_96);

// JC1060P470: 7" IPS, 1024x600 (landscape), colour. Built with UI_PROFILE_LCD as well.
const Metrics M = {
    1024, 600,
    8, 8, 1008, 164, 14, 18,  // band
    178, 220,                 // middle row
    402, 170,                 // graph
    420,                      // middle column (the glucose value); the sides are 302 each
    573, 12,                  // error strip
    190,                      // tallH
    150, 124,                 // arrow box, length
    160, 120, 126, 6, 3, 6,   // freshness bar
    72, 18, 12, 32,           // graph margins
    5, 4, 9, 8, 12, 40, 8, 5,  // graph strokes and labels
    &font_ui_20, &font_ui_24, &font_ui_32, &font_ui_40, &font_ui_64, &font_big_160, &font_big_128,
    &font_ui_96, &font_big_184,
    360,
};

#elif defined(UI_PROFILE_LCD)

LV_FONT_DECLARE(font_lcd_12);
LV_FONT_DECLARE(font_lcd_13);
LV_FONT_DECLARE(font_lcd_18);
LV_FONT_DECLARE(font_lcd_24);
LV_FONT_DECLARE(font_lcd_34);
LV_FONT_DECLARE(font_lcd_big_84);
LV_FONT_DECLARE(font_lcd_big_64);

// JC3248W535: 3.5" IPS, 480x320 (landscape), colour.
const Metrics M = {
    480, 320,
    4, 6, 472, 87, 7, 9,     // band
    96, 107,                  // middle row
    215, 90,                  // graph
    0,                        // middle column: a third
    306, 6,                   // error strip
    100,                      // tallH
    80, 60,                   // arrow box, length
    82, 62, 64, 3, 2, 3,      // freshness bar
    40, 10, 7, 18,            // graph margins
    3, 2, 5, 4, 7, 22, 5, 3,  // graph strokes and labels
    &font_lcd_12, &font_lcd_13, &font_lcd_18, &font_lcd_24, &font_lcd_34, &font_lcd_big_84, &font_lcd_big_64,
    &font_lcd_34, &font_lcd_big_84,
    190,
};

#else

// reTerminal E1001: 7.5" e-paper, 800x480, black and white.
const Metrics M = {
    800, 480,
    0, 0, 800, 140, 0, 14,    // band: the top row
    140, 200,                 // middle row
    340, 140,                 // graph: the rest of the screen
    320,                      // middle column (the glucose value); the sides are 240 each
    454, 10,                  // error strip (drawn over the bottom of the graph)
    150,                      // tallH
    130, 112,                 // arrow box, length
    140, 100, 98, 5, 3, 5,    // freshness bar
    56, 14, 10, 26,           // graph margins
    4, 3, 7, 6, 9, 30, 7, 4,  // graph strokes and labels
    &font_ui_16, &font_ui_20, &font_ui_24, &font_ui_32, &font_ui_48, &font_big_128, &font_big_96,
    &font_ui_72, &font_big_144,
    280,
};

#endif
