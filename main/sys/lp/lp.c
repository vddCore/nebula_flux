#include <string.h>

#include "util/cpu.h"
#include "sys/lp.h"

static void free_bar_buffer(bar_buffer_t* buf)
{
    if (buf)
    {
        if (buf->opacity)
        {
            free(buf->opacity);
        }

        if (buf->color)
        {
            free(buf->color);
        }

        free(buf);
    }
}

static bar_buffer_t* alloc_bar_buffer(const uint8_t pixel_count)
{
    bar_buffer_t* buf = calloc(1, sizeof(bar_buffer_t));

    if (buf)
    {
        buf->pixel_count = pixel_count;

        buf->opacity = calloc(1, sizeof(uint8_t) * pixel_count);
        if (!buf->opacity)
        {
            goto __err;
        }

        for (uint8_t i = 0; i < pixel_count; i++)
        {
            buf->opacity[i] = 64;
        }

        buf->color = calloc(pixel_count, sizeof(*buf->color));
        if (!buf->color)
        {
            goto __err;
        }
    }

__ret:
    return buf;

__err:
    free_bar_buffer(buf);
    buf = NULL;
    goto __ret;
}

nebula_err_t lp_init(ws2812_t* ws2812, lp_context_t** out_context)
{
    nebula_err_t result = NEBULA_OK;

    if (!ws2812 || !out_context)
    {
        result = NEBULA_ERR_INVALID_PARAMETER;
        goto __err;
    }

    lp_context_t* context = calloc(1, sizeof(lp_context_t));

    if (!context)
    {
        result = NEBULA_ERR_OUT_OF_MEMORY;
        goto __err;
    }

    context->ws2812 = ws2812;
    context->progbar = alloc_bar_buffer(LP_ROW_LENGTH);
    if (!context->progbar)
    {
        result = NEBULA_ERR_OUT_OF_MEMORY;
        goto __err;
    }

    context->statbar = alloc_bar_buffer(LP_ROW_LENGTH);
    if (!context->statbar)
    {
        result = NEBULA_ERR_OUT_OF_MEMORY;
        goto __err;
    }

    *out_context = context;
__ret:
    return result;

__err:
    goto __ret;
}

nebula_err_t lp_progbar_pixel(
    const lp_context_t* context,
    const uint8_t x,
    const uint8_t r,
    const uint8_t g,
    const uint8_t b)
{
    nebula_err_t result = NEBULA_OK;

    if (!context)
    {
        result = NEBULA_ERR_INVALID_PARAMETER;
        goto __ret;
    }

    const uint8_t pixel_count = context->progbar->pixel_count;

    if (x >= pixel_count)
    {
        result = NEBULA_ERR_INVALID_PARAMETER;
        goto __ret;
    }

    context->progbar->color[pixel_count - x - 1][0] = g;
    context->progbar->color[pixel_count - x - 1][1] = r;
    context->progbar->color[pixel_count - x - 1][2] = b;

__ret:
    return result;
}

nebula_err_t lp_progbar_opacity(
    const lp_context_t* context,
    const uint8_t x,
    const uint8_t a)
{
    nebula_err_t result = NEBULA_OK;

    if (!context)
    {
        result = NEBULA_ERR_INVALID_PARAMETER;
        goto __ret;
    }

    const uint8_t pixel_count = context->progbar->pixel_count;

    if (x >= pixel_count)
    {
        result = NEBULA_ERR_INVALID_PARAMETER;
        goto __ret;
    }

    context->progbar->opacity[pixel_count - x - 1] = a;

__ret:
    return result;
}


nebula_err_t lp_statbar_pixel(
    const lp_context_t* context,
    const uint8_t x,
    const uint8_t r,
    const uint8_t g,
    const uint8_t b)
{
    nebula_err_t result = NEBULA_OK;

    if (!context)
    {
        result = NEBULA_ERR_INVALID_PARAMETER;
        goto __ret;
    }

    const uint8_t pixel_count = context->statbar->pixel_count;

    if (x >= pixel_count)
    {
        result = NEBULA_ERR_INVALID_PARAMETER;
        goto __ret;
    }

    context->statbar->color[pixel_count - x - 1][0] = g;
    context->statbar->color[pixel_count - x - 1][1] = r;
    context->statbar->color[pixel_count - x - 1][2] = b;

__ret:
    return result;
}

nebula_err_t lp_statbar_opacity(
    const lp_context_t* context,
    const uint8_t x,
    const uint8_t a)
{
    nebula_err_t result = NEBULA_OK;

    if (!context)
    {
        result = NEBULA_ERR_INVALID_PARAMETER;
        goto __ret;
    }

    const uint8_t pixel_count = context->statbar->pixel_count;

    if (x >= pixel_count)
    {
        result = NEBULA_ERR_INVALID_PARAMETER;
        goto __ret;
    }

    context->statbar->opacity[pixel_count - x - 1] = a;

__ret:
    return result;
}

nebula_err_t lp_render(const lp_context_t* context)
{
    nebula_err_t result = NEBULA_OK;

    if (!context)
    {
        result = NEBULA_ERR_INVALID_PARAMETER;
        goto __ret;
    }

    if (!context->ws2812)
    {
        result = NEBULA_ERR_INVALID_PARAMETER;
        goto __ret;
    }

    const ws2812_t* ws2812 = context->ws2812;
    const uint8_t stat_count = context->statbar->pixel_count;
    const uint8_t prog_count = context->progbar->pixel_count;
    uint8_t final_r, final_g, final_b;

    for (uint8_t i = 0; i < stat_count; i++) {
        final_r = context->statbar->color[i][1] * context->statbar->opacity[i] / 255;
        final_g = context->statbar->color[i][0] * context->statbar->opacity[i] / 255;
        final_b = context->statbar->color[i][2] * context->statbar->opacity[i] / 255;

        ws2812_set_led(ws2812, i, final_r, final_g, final_b);
    }

    for (uint8_t i = 0; i < prog_count; i++) {
        final_r = context->progbar->color[i][1] * context->progbar->opacity[i] / 255;
        final_g = context->progbar->color[i][0] * context->progbar->opacity[i] / 255;
        final_b = context->progbar->color[i][2] * context->progbar->opacity[i] / 255;

        ws2812_set_led(ws2812, stat_count + (prog_count - i - 1), final_r, final_g, final_b);
    }

    ws2812_render(ws2812);
__ret:
    return result;
}
