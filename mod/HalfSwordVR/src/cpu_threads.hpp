// Where the game's threads run on the processor, and moving the busy ones to their own fast cores.
//
// The "CPU" log lines (with each Perf line) show the processor's cores (fast/efficient, SMT pairs, clocks), how
// busy each logical CPU was, and for each engine thread (game, render, RHI, the task workers by name) its CPU time
// a frame, priority, allowed cores, ideal core, and for the game and render threads the CPUs they really ran on.
//
// cpu_place moves threads: 1 = the render thread gets a free fast physical core of its own, 2 = the game thread
// and the RHI thread too; cpu_place_workers_off keeps the engine's task workers off those cores. 0 = the engine's
// own placement. All of it runs on a low-priority thread of its own; the game and render threads only note which
// CPU they are on (one atomic add a frame).
#pragma once

namespace hsvr::cpu
{
    // Game thread, once a frame (engine tick).
    void note_game_thread();
    // Render thread, once a view (stereo device callback).
    void note_render_thread();
    // Starts the watcher thread once (game thread, any time after the mod loads).
    void start();
} // namespace hsvr::cpu
