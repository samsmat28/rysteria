#include <emscripten.h>
static int show_full=0,btn_ok=0;
EMSCRIPTEN_KEEPALIVE void rr_tmap(void){show_full=!show_full;}
// Copyright (C) 2024 Paul Johnson
// Copyright (C) 2024-2025 Maxim Nesterov

// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Affero General Public License as
// published by the Free Software Foundation, either version 3 of the
// License, or (at your option) any later version.

// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Affero General Public License for more details.

// You should have received a copy of the GNU Affero General Public License
// along with this program.  If not, see <https://www.gnu.org/licenses/>.

#include <Client/Ui/Ui.h>

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include <Client/Assets/RenderFunctions.h>
#include <Client/Game.h>
#include <Client/Renderer/Renderer.h>
#include <Client/Simulation.h>
#include <Client/Ui/Engine.h>
#include <Shared/StaticData.h>

struct rr_renderer minimap;

static uint8_t previous_biome = 255;

#define DRAW_MINIMAP(renderer, grid)                                           \
    if (arena->biome != previous_biome)                                        \
    {                                                                          \
        previous_biome = arena->biome;                                         \
        float s = this->abs_width / (float)maze_dim;                          \
        rr_renderer_set_dimensions(renderer, s *maze_dim, s *maze_dim);        \
        (renderer)->state.filter.color = 0xffffffff;                           \
        for (int32_t x = 0; x < maze_dim; ++x)                                 \
            for (int32_t y = 0; y < maze_dim; ++y)                             \
            {                                                                  \
                uint8_t at = grid[y * maze_dim + x].value;                     \
                uint8_t difficulty = grid[y * maze_dim + x].difficulty / 4;    \
                if (at == 1)                                                   \
                {                                                              \
                    if (difficulty % 2 == 0)                                   \
                        (renderer)->state.filter.amount =                      \
                            (difficulty >= 4 && difficulty <= 8) ||            \
                            difficulty == 12 ? 0.3 : 0.5;                      \
                    rr_renderer_set_fill( \
                        renderer, RR_RARITY_COLORS[difficulty / 2]); \
                    rr_renderer_begin_path(renderer);                          \
                    rr_renderer_fill_rect(renderer, x *s, y *s, s, s);         \
                }                                                              \
                else if (at != 0)                                              \
                {                                                              \
                    for (int8_t i = -1; i <= 1; ++i)                           \
                        for (int8_t j = -1; j <= 1; ++j)                       \
                    {                                                          \
                        if (x + i < 0 || x + i >= maze_dim ||                  \
                            y + j < 0 || y + j >= maze_dim)                    \
                            continue;                                          \
                        uint8_t potential =                                    \
                            grid[(y + j) * maze_dim + (x + i)].difficulty / 4; \
                        if (potential > difficulty)                            \
                            difficulty = potential;                            \
                    }                                                          \
                    uint8_t left = (at >> 1) & 1;                              \
                    uint8_t top = at & 1;                                      \
                    uint8_t inverse = (at >> 3) & 1;                           \
                    if (difficulty % 2 == 0)                                   \
                        (renderer)->state.filter.amount =                      \
                            (difficulty >= 4 && difficulty <= 8) ||            \
                            difficulty == 12 ? 0.3 : 0.5;                      \
                    rr_renderer_set_fill( \
                        renderer, RR_RARITY_COLORS[difficulty / 2]); \
                    rr_renderer_begin_path(renderer);                          \
                    rr_renderer_move_to(renderer, (x + inverse ^ left) * s,    \
                                        (y + inverse ^ top) * s);              \
                    float start_angle = 0;                                     \
                    if (top == 0 && left == 1)                                 \
                        start_angle = M_PI / 2;                                \
                    else if (top == 1 && left == 1)                            \
                        start_angle = M_PI;                                    \
                    else if (top == 1 && left == 0)                            \
                        start_angle = M_PI * 3 / 2;                            \
                    rr_renderer_partial_arc(renderer, (x + left) * s,          \
                                            (y + top) * s, s, start_angle,     \
                                            start_angle + M_PI / 2, 0);        \
                    rr_renderer_fill(renderer);                                \
                }                                                              \
                (renderer)->state.filter.amount = 0;                           \
            }                                                                  \
    }

static void minimap_on_render(struct rr_ui_element *this, struct rr_game *game)
{
    if (!game->simulation_ready)
        return;
    struct rr_renderer *renderer = game->renderer;
    struct rr_component_arena *arena =
        rr_simulation_get_arena(game->simulation, game->player_info->arena);
    float grid_size = RR_MAZES[arena->biome].grid_size;
    uint32_t maze_dim = RR_MAZES[arena->biome].maze_dim;
        struct rr_maze_grid *grid = RR_MAZES[arena->biome].maze;
    if(!btn_ok){btn_ok=1;EM_ASM({window.addEventListener("keydown",function(e){if((e.key==="n"||e.key==="N"||e.code==="KeyN")&&document.activeElement.tagName!=="INPUT"){if(typeof _rr_tmap==="function")_rr_tmap();}});});}
    struct rr_component_physical *me=(game->player_infos[0]!=RR_NULL_ENTITY)?rr_simulation_get_physical(game->simulation,rr_simulation_get_player_info(game->simulation,game->player_infos[0])->flower_id):NULL;
    if(show_full){this->abs_width=this->width=this->abs_height=this->height=440;rr_ui_set_justify(this,0,0);rr_renderer_set_fill(renderer,0xffd6be96);rr_renderer_begin_path(renderer);rr_renderer_rect(renderer,-228,-228,456,456);rr_renderer_fill(renderer);DRAW_MINIMAP(&minimap,grid);rr_renderer_scale(renderer,this->abs_width/minimap.width);rr_renderer_draw_image(renderer,&minimap);rr_renderer_scale(renderer,minimap.width/this->abs_width);}else{this->abs_width=this->width=320;this->abs_height=this->height=160;rr_ui_set_justify(this,1,-1);float hw=640.0f,hh=320.0f,sx=0.25f,sy=0.25f;rr_renderer_set_fill(renderer,0xff52b035);rr_renderer_begin_path(renderer);rr_renderer_rect(renderer,-160,-80,320,160);rr_renderer_fill(renderer);if(me){for(int gy=(int)((me->lerp_y-hh)/grid_size)-1;gy<=(int)((me->lerp_y+hh)/grid_size)+1;gy++)for(int gx=(int)((me->lerp_x-hw)/grid_size)-1;gx<=(int)((me->lerp_x+hw)/grid_size)+1;gx++)if(gx<0||gy<0||gx>=(int)maze_dim||gy>=(int)maze_dim||grid[gy*maze_dim+gx].value==0){float x0=fmaxf((gx*grid_size-me->lerp_x)*sx,-160),y0=fmaxf((gy*grid_size-me->lerp_y)*sy,-80),x1=fminf(((gx+1)*grid_size-me->lerp_x)*sx,160),y1=fminf(((gy+1)*grid_size-me->lerp_y)*sy,80);if(x1>x0&&y1>y0){rr_renderer_set_fill(renderer,0xff243b82);rr_renderer_begin_path(renderer);rr_renderer_rect(renderer,x0,y0,x1-x0,y1-y0);rr_renderer_fill(renderer);}}for(uint32_t m=0;m<game->simulation->mob_count;m++){EntityIdx id=game->simulation->mob_vector[m];struct rr_component_physical *mp=rr_simulation_get_physical(game->simulation,id);struct rr_component_mob *mc=rr_simulation_get_mob(game->simulation,id);if(!mp||!mc)continue;float dx=mp->lerp_x-me->lerp_x,dy=mp->lerp_y-me->lerp_y;if(fabsf(dx)<=hw&&fabsf(dy)<=hh){rr_renderer_set_fill(renderer,RR_RARITY_COLORS[mc->rarity<9?mc->rarity:0]);rr_renderer_set_stroke(renderer,0xff000000);rr_renderer_set_line_width(renderer,1.5f);rr_renderer_begin_path(renderer);rr_renderer_rect(renderer,dx*sx-4.5f,dy*sy-4.5f,9,9);rr_renderer_fill(renderer);rr_renderer_stroke(renderer);}}}rr_renderer_set_fill(renderer,0xffffffff);rr_renderer_set_stroke(renderer,0xff000000);rr_renderer_set_line_width(renderer,2);rr_renderer_begin_path(renderer);rr_renderer_rect(renderer,-4.5f,-4.5f,9,9);rr_renderer_fill(renderer);rr_renderer_stroke(renderer);return;}
    rr_renderer_set_line_width(renderer, 2);
    if (arena->biome == rr_biome_id_minecraft) {
        rr_renderer_set_text_align(renderer, 1);
        rr_renderer_set_text_baseline(renderer, 1);
        rr_renderer_set_text_size(renderer, 11);
        rr_renderer_set_line_width(renderer, 2.5f);
        rr_renderer_set_fill(renderer, 0xffffffff);
        rr_renderer_set_stroke(renderer, 0xff111111);
        for (int k = 0; k < 5; k++) {
            const char *lbl = (k==0)?"MAIN" : (k==1)?"FOREST" : (k==2)?"DESERT" : (k==3)?"WINTER" : "JUNGLE";
            float mx = (k==0)?0.0f : (k==1)?-0.29f : (k==2)?0.29f : (k==3)?-0.29f : 0.29f;
            float my = (k==0)?0.0f : (k==1)?-0.29f : (k==2)?-0.29f : (k==3)?0.29f : 0.29f;
            rr_renderer_begin_path(renderer);
            rr_renderer_stroke_text(renderer, lbl, this->abs_width * mx, this->abs_height * my);
            rr_renderer_fill_text(renderer, lbl, this->abs_width * mx, this->abs_height * my);
        }
    }
    if (arena->biome == rr_biome_id_garden) {
        rr_renderer_set_fill(renderer, 0xffef4444);
        rr_renderer_begin_path(renderer);
        rr_renderer_arc(renderer, this->abs_width * (57.0f / 64.0f - 0.5f), this->abs_height * (32.0f / 64.0f - 0.5f), 4.5f);
        rr_renderer_fill(renderer);
    }
    if (arena->biome == rr_biome_id_pvp)
    {
        rr_renderer_set_fill(renderer, 0xffff0000);
        renderer->state.filter.amount = 0.2;
        rr_renderer_set_stroke(renderer, 0xffff0000);
        renderer->state.filter.amount = 0;
        for (uint32_t i = 0; i < RR_MAX_CLIENT_COUNT; ++i)
        {
            if (game->arena_player_infos[i] == RR_NULL_ENTITY)
                continue;
            struct rr_component_player_info *player_info =
                rr_simulation_get_player_info(game->simulation,
                                              game->arena_player_infos[i]);
            if (player_info->arena != game->player_info->arena)
                continue;
            if (player_info->flower_id == RR_NULL_ENTITY)
                continue;
            struct rr_component_physical *physical =
                rr_simulation_get_physical(game->simulation,
                                           player_info->flower_id);
            rr_renderer_begin_path(renderer);
            rr_renderer_arc(
                renderer,
                this->abs_width *
                    (physical->lerp_x / (grid_size * maze_dim) - 0.5),
                this->abs_height *
                    (physical->lerp_y / (grid_size * maze_dim) - 0.5),
                4);
            rr_renderer_fill(renderer);
            rr_renderer_stroke(renderer);
        }
    }
    rr_renderer_set_fill(renderer, 0xffff00ff);
    renderer->state.filter.amount = 0.2;
    rr_renderer_set_stroke(renderer, 0xffff00ff);
    renderer->state.filter.amount = 0;
    if ((arena->biome == rr_biome_id_plains || arena->biome == rr_biome_id_garden) || arena->biome == rr_biome_id_garden) {
        struct rr_maze_declaration const *mdecl = &RR_MAZES[arena->biome];
        for (uint32_t ci = 0; ci < mdecl->checkpoint_count; ++ci) {
            float mx = this->abs_width * (mdecl->checkpoints[ci].spawn_x / 160.0f - 0.5f);
            float my = this->abs_height * (mdecl->checkpoints[ci].spawn_y / 160.0f - 0.5f);
            rr_renderer_set_fill(renderer, 0xffffaa22);
            rr_renderer_set_stroke(renderer, 0xff111111);
            rr_renderer_set_line_width(renderer, 1.5f);
            rr_renderer_begin_path(renderer);
            rr_renderer_arc(renderer, mx, my, 4.0f);
            rr_renderer_fill(renderer);
            rr_renderer_stroke(renderer);
        }
    }
    for (uint32_t i = RR_SQUAD_MEMBER_COUNT; i > 0; --i)
    {
        if (game->player_infos[i - 1] == RR_NULL_ENTITY)
            continue;
        struct rr_component_player_info *player_info =
            rr_simulation_get_player_info(game->simulation,
                                          game->player_infos[i - 1]);
        if (player_info->arena != game->player_info->arena)
            continue;
        if (player_info->flower_id == RR_NULL_ENTITY)
            continue;
        struct rr_component_physical *physical =
            rr_simulation_get_physical(game->simulation,
                                       player_info->flower_id);
        if (i == 1)
        {
            rr_renderer_set_fill(renderer, 0xff0080ff);
            renderer->state.filter.amount = 0.2;
            rr_renderer_set_stroke(renderer, 0xff0080ff);
            renderer->state.filter.amount = 0;
        }
        rr_renderer_begin_path(renderer);
        rr_renderer_arc(
            renderer,
            this->abs_width *
                (physical->lerp_x / (grid_size * maze_dim) - 0.5),
            this->abs_height *
                (physical->lerp_y / (grid_size * maze_dim) - 0.5),
            4);
        rr_renderer_fill(renderer);
        rr_renderer_stroke(renderer);
    }
}

static void minimap_redraw(void *captures)
{
    previous_biome = 255;
}

struct rr_ui_element *rr_ui_minimap_init(struct rr_game *game)
{
    struct rr_ui_element *this = rr_ui_element_init();

    this->abs_width = this->width = this->abs_height = this->height = 250;
    this->on_render = minimap_on_render;
    rr_renderer_init(&minimap);
    minimap.on_context_restore = minimap_redraw;
    return rr_ui_set_justify(this, 1, -1);
}