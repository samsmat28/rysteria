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

#include <Server/Waves.h>

#include <math.h>
#include <stdlib.h>

#include <Server/Simulation.h>
#include <Shared/StaticData.h>
#include <Shared/Utilities.h>

uint32_t get_spawn_rarity(float difficulty)
{
    if (difficulty < 1)
        difficulty = 1;
    double rarity_seed = rr_frand();
    uint32_t rarity_cap = rr_rarity_id_common + (difficulty + 7) / 8;
    if (rarity_cap > rr_rarity_id_gods)
        rarity_cap = rr_rarity_id_gods;
    uint32_t rarity = rarity_cap >= 2 ? rarity_cap - 2 : 0;
    for (; rarity < rarity_cap; ++rarity)
        if (pow(1 - (1 - RR_MOB_WAVE_RARITY_COEFFICIENTS[rarity + 1]) * 0.3,
                pow(1.5, difficulty)) >= rarity_seed)
            break;
    return rarity;
}

uint8_t get_spawn_id(uint8_t biome, struct rr_maze_grid *zone)
{
    if (biome == rr_biome_id_nether) {
        float diff = zone ? zone->difficulty : 1.0f; double r = rr_frand();
        if (diff <= 20.0f) return r < 0.45 ? rr_mob_id_fire_worker_ant : (r < 0.80 ? rr_mob_id_fire_soldier_ant : rr_mob_id_rock);
        if (diff <= 48.0f) return r < 0.35 ? rr_mob_id_carnotaurus : (r < 0.75 ? rr_mob_id_fire_soldier_ant : rr_mob_id_queen_fire_ant);
        return r < 0.35 ? rr_mob_id_volcano : (r < 0.68 ? rr_mob_id_titanoboa : rr_mob_id_meteor);
    }
    if (biome == rr_biome_id_minecraft) {
        float difficulty = zone ? zone->difficulty : 1.0f; double r = rr_frand();
        if (difficulty <= 10.0f) {
            if (r < 0.14f) return rr_mob_id_bubble;
            if (r < 0.29f) return rr_mob_id_crab;
            if (r < 0.43f) return rr_mob_id_jellyfish;
            if (r < 0.57f) return rr_mob_id_starfish;
            if (r < 0.71f) return rr_mob_id_shell;
            if (r < 0.86f) return rr_mob_id_clownfish;
            return rr_mob_id_seahorse;
        }
        else if (difficulty <= 18.0f) {
            if (r < 0.33f) return rr_mob_id_pufferfish;
            if (r < 0.67f) return rr_mob_id_hermit_crab;
            return rr_mob_id_coral_golem;
        }
        else if (difficulty <= 26.0f) {
            if (r < 0.33f) return rr_mob_id_moray_eel;
            if (r < 0.67f) return rr_mob_id_stingray;
            return rr_mob_id_sea_turtle;
        }
        else if (difficulty <= 34.0f) {
            if (r < 0.33f) return rr_mob_id_octopus;
            if (r < 0.67f) return rr_mob_id_swordfish;
            return rr_mob_id_electric_eel;
        }
        else if (difficulty <= 42.0f) {
            if (r < 0.5f) return rr_mob_id_anglerfish;
            return rr_mob_id_nautilus;
        }
        else if (difficulty <= 50.0f) {
            if (r < 0.5f) return rr_mob_id_great_white;
            return rr_mob_id_king_crab;
        }
        else if (difficulty <= 58.0f) {
            if (r < 0.5f) return rr_mob_id_megalodon;
            return rr_mob_id_kraken_spawn;
        }
        else if (difficulty <= 65.0f) {
            if (r < 0.5f) return rr_mob_id_trident_guardian;
            return rr_mob_id_void_ray;
        }
        else if (difficulty <= 70.0f) {
            if (r < 0.5f) return rr_mob_id_storm_kraken;
            return rr_mob_id_omega_shark;
        }
        else if (difficulty <= 74.0f) {
            if (r < 0.5f) return rr_mob_id_hyper_hydra;
            return rr_mob_id_celestial_whale;
        }
        else {
            if (r < 0.5f) return rr_mob_id_abyssal_leviathan;
            return rr_mob_id_thalassa_core;
        }
    }
    if (biome == rr_biome_id_plains) {
        float diff = zone ? zone->difficulty : 1.0f; double r = rr_frand();
        if (diff <= 20.0f) {
            if (r < 0.15) return rr_mob_id_aphid;
            if (r < 0.30) return rr_mob_id_grasshopper;
            if (r < 0.44) return rr_mob_id_cricket;
            if (r < 0.58) return rr_mob_id_butterfly;
            if (r < 0.72) return rr_mob_id_earthworm;
            if (r < 0.86) return rr_mob_id_caterpillar;
            return rr_mob_id_snail;
        }
        if (diff <= 48.0f) {
            if (r < 0.14) return rr_mob_id_mosquito;
            if (r < 0.28) return rr_mob_id_firefly;
            if (r < 0.42) return rr_mob_id_wasp;
            if (r < 0.56) return rr_mob_id_dragonfly;
            if (r < 0.70) return rr_mob_id_bumblebee;
            if (r < 0.85) return rr_mob_id_pill_bug;
            return rr_mob_id_wolf_spider;
        }
        if (r < 0.16) return rr_mob_id_mantis;
        if (r < 0.32) return rr_mob_id_stag_beetle;
        if (r < 0.48) return rr_mob_id_rhino_beetle;
        if (r < 0.64) return rr_mob_id_meadow_centipede;
        if (r < 0.80) return rr_mob_id_wolf_spider;
        if (r < 0.92) return rr_mob_id_dandelion;
        return rr_mob_id_queen_hornet;
    }
    if (biome == rr_biome_id_pvp)
    {
        long idx = zone - (const struct rr_maze_grid *)RR_MAZE_PVP;
        int gx = (idx >= 0 && idx < 160 * 160) ? (int)(idx % 160) : 44;
        int gy = (idx >= 0 && idx < 160 * 160) ? (int)(idx / 160) : 56;
        double r_ant = rr_frand();

        // ПРАВЫЙ СЕКТОР (gx >= 85): Лабиринт Термитов + глубокие Черви (gy >= 122)
        if (gx >= 85)
        {
            if (gy >= 122 && r_ant < 0.35) return rr_mob_id_worm;
            if (r_ant < 0.55) return rr_mob_id_termite_worker;
            if (r_ant < 0.88) return rr_mob_id_termite_soldier;
            if (r_ant < 0.98) return rr_mob_id_termite_egg;
            return rr_mob_id_queen_termite;
        }
        // ВЕРХНИЙ СЕКТОР (gx < 85 && gy < 64): Тоннели Обычных Муравьёв
        if (gy < 64)
        {
            if (r_ant < 0.55) return rr_mob_id_worker_ant;
            if (r_ant < 0.88) return rr_mob_id_soldier_ant;
            if (r_ant < 0.98) return rr_mob_id_ant_egg;
            return rr_mob_id_queen_ant;
        }
        // НИЖНИЙ-ЛЕВЫЙ СЕКТОР (gx < 85 && gy >= 64): Пещеры Огненных Муравьёв
        if (r_ant < 0.55) return rr_mob_id_fire_worker_ant;
        if (r_ant < 0.88) return rr_mob_id_fire_soldier_ant;
        if (r_ant < 0.98) return rr_mob_id_fire_ant_egg;
        return rr_mob_id_queen_fire_ant;
    }
     if (biome == rr_biome_id_hell_creek)
    {
        float diff = zone ? zone->difficulty : 1.0f;
        double r = rr_frand();
        if (diff <= 18.0f) {
            if (r < 0.24) return rr_mob_id_compsognathus;
            if (r < 0.46) return rr_mob_id_stegosaurus;
            if (r < 0.65) return rr_mob_id_triceratops;
            if (r < 0.84) return rr_mob_id_dilophosaurus;
            return rr_mob_id_fern;
        } else if (diff <= 38.0f) {
            if (r < 0.24) return rr_mob_id_spinosaurus;
            if (r < 0.46) return rr_mob_id_carnotaurus;
            if (r < 0.68) return rr_mob_id_brachiosaurus;
            if (r < 0.86) return rr_mob_id_dakotaraptor;
            return rr_mob_id_pteranodon;
        } else if (diff <= 56.0f) {
            if (r < 0.28) return rr_mob_id_therizinosaurus;
            if (r < 0.56) return rr_mob_id_mosasaurus;
            if (r < 0.80) return rr_mob_id_quetzalcoatlus;
            return rr_mob_id_trex;
        } else {
            if (r < 0.30) return rr_mob_id_titanoboa;
            if (r < 0.58) return rr_mob_id_volcano;
            if (r < 0.82) return rr_mob_id_trex;
            return rr_mob_id_meteor;
        }
    }
    double *table =
        biome < rr_biome_id_garden ? RR_HELL_CREEK_MOB_ID_RARITY_COEFFICIENTS
                                   : RR_GARDEN_MOB_ID_RARITY_COEFFICIENTS;
    double seed = rr_frand();
    uint8_t id = 0;
    for (; id < rr_mob_id_max - 1; ++id)
        if (seed <= table[id])
            break;
    return id;
}

int should_spawn_at(uint8_t id, uint8_t rarity)
{
    return rarity >= RR_MOB_DATA[id].min_rarity &&
           rarity <= RR_MOB_DATA[id].max_rarity;
}