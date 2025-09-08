
#pragma once

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct NyanchuEngine NyanchuEngine;

NyanchuEngine* nyanchu_engine_create();
void nyanchu_engine_destroy(NyanchuEngine* engine);

bool nyanchu_engine_init(NyanchuEngine* engine);
void nyanchu_engine_shutdown(NyanchuEngine* engine);
bool nyanchu_engine_is_running(NyanchuEngine* engine);

void nyanchu_engine_poll_events(NyanchuEngine* engine);
void nyanchu_engine_begin_frame(NyanchuEngine* engine);
void nyanchu_engine_end_frame(NyanchuEngine* engine);

void nyanchu_engine_draw_mesh(NyanchuEngine* engine, const char* mesh_name);

#ifdef __cplusplus
}
#endif
