#include "bsp_rhythm.h"
#include "bsp_tick.h"
#include "bsp_rgbled.h"

typedef struct {
    uint8_t  on;     /* 1 = colour on, 0 = off */
    uint16_t ms;     /* duration of this step */
} rhythm_step_t;

typedef struct {
    uint8_t               colour;
    const rhythm_step_t  *steps;
    uint8_t               step_count;
} rhythm_mode_t;

/* Mode 1: green  - steady 200ms on / 200ms off */
static const rhythm_step_t s_green[] = {
    { 1U, 200U }, { 0U, 200U }
};

/* Mode 2: blue   - double flash */
static const rhythm_step_t s_blue[] = {
    { 1U, 100U }, { 0U, 100U }, { 1U, 100U }, { 0U, 500U }
};

/* Mode 3: red    - slow long flash */
static const rhythm_step_t s_red[] = {
    { 1U, 600U }, { 0U, 400U }
};

/* Mode 4: cyan (green+blue) - triple flash */
static const rhythm_step_t s_cyan[] = {
    { 1U, 80U }, { 0U, 80U },
    { 1U, 80U }, { 0U, 80U },
    { 1U, 80U }, { 0U, 560U }
};

/* Mode 5: magenta (red+blue) - long + short */
static const rhythm_step_t s_magenta[] = {
    { 1U, 300U }, { 0U, 100U }, { 1U, 100U }, { 0U, 500U }
};

/* Mode 6: yellow (red+green) - long on, short off */
static const rhythm_step_t s_yellow[] = {
    { 1U, 1200U }, { 0U, 200U }
};

/* Mode 7: white (red+green+blue) - SOS-like triple flash */
static const rhythm_step_t s_white[] = {
    { 1U, 100U }, { 0U, 100U },
    { 1U, 100U }, { 0U, 100U },
    { 1U, 100U }, { 0U, 700U }
};

static const rhythm_mode_t s_modes[] = {
    { COLOR_G,         s_green,   (uint8_t)(sizeof(s_green)   / sizeof(s_green[0]))   },
    { COLOR_B,         s_blue,    (uint8_t)(sizeof(s_blue)    / sizeof(s_blue[0]))    },
    { COLOR_R,         s_red,     (uint8_t)(sizeof(s_red)     / sizeof(s_red[0]))     },
    { COLOR_CYAN,      s_cyan,    (uint8_t)(sizeof(s_cyan)    / sizeof(s_cyan[0]))    },
    { COLOR_MAGENTA,   s_magenta, (uint8_t)(sizeof(s_magenta) / sizeof(s_magenta[0])) },
    { COLOR_YELLOW,    s_yellow,  (uint8_t)(sizeof(s_yellow)  / sizeof(s_yellow[0]))  },
    { COLOR_WHITE,     s_white,   (uint8_t)(sizeof(s_white)   / sizeof(s_white[0]))   }
};

#define MODE_COUNT ((uint8_t)(sizeof(s_modes) / sizeof(s_modes[0])))

static uint8_t  s_mode       = 0U;
static uint8_t  s_step       = 0U;
static uint8_t  s_running    = 0U;
static uint32_t s_step_start = 0U;

void Rhythm_Init(void)
{
    s_mode    = 0U;
    s_step    = 0U;
    s_running = 0U;
    RGBLED_SetColor(0U);
}

void Rhythm_NextMode(void)
{
    if (s_running == 0U) {
        s_running = 1U;
        s_mode    = 0U;              /* first press starts with green */
    } else {
        s_mode = (uint8_t)((s_mode + 1U) % MODE_COUNT);
    }

    s_step       = 0U;
    s_step_start = Tick_GetMs();
    RGBLED_SetColor(s_modes[s_mode].steps[0].on ? s_modes[s_mode].colour : 0U);
}

void Rhythm_Task(void)
{
    const rhythm_mode_t *mode;

    if (s_running == 0U) {
        return;
    }

    mode = &s_modes[s_mode];

    if ((uint32_t)(Tick_GetMs() - s_step_start) >= mode->steps[s_step].ms) {
        s_step_start = Tick_GetMs();

        s_step++;
        if (s_step >= mode->step_count) {
            s_step = 0U;
        }

        RGBLED_SetColor(mode->steps[s_step].on ? mode->colour : 0U);
    }
}

uint8_t Rhythm_GetMode(void)
{
    return s_mode;
}
