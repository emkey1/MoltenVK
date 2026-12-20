/*
 * MVKAOKGPUGate.h -- AOK VM (from iSH-AOK's MoltenVK, 71755f3fd0)
 *
 * iOS refuses GPU work from an app in the background: a command buffer
 * committed there fails with MTLCommandBufferErrorNotPermitted, and MoltenVK
 * took that for a lost GPU, so a guest waiting on its fences hung for good.
 * A machine that runs in the background submits whenever its guest does, so
 * the app closes this gate as it enters the background and opens it again as
 * it returns; until then every commit waits here. Defined in MVKQueue.mm.
 */

#pragma once

#ifdef __cplusplus
extern "C" {
#endif

/** Whether command buffers may be committed. Any thread; the app looks it up with dlsym. */
__attribute__((visibility("default"))) void mvkAOKSetGPUAllowed(int allowed);

#ifdef __cplusplus
}

/** Waits while the gate is closed. Call just before committing. */
void mvkAOKWaitGPUAllowed();
#endif
