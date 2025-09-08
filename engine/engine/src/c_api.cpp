
#include <nyanchu/c_api.h>
#include <nyanchu/engine.h>

extern "C" {

NyanchuEngine* nyanchu_engine_create() {
    return reinterpret_cast<NyanchuEngine*>(new nyanchu::Engine());
}

void nyanchu_engine_destroy(NyanchuEngine* engine) {
    delete reinterpret_cast<nyanchu::Engine*>(engine);
}

bool nyanchu_engine_init(NyanchuEngine* engine) {
    return reinterpret_cast<nyanchu::Engine*>(engine)->init();
}

void nyanchu_engine_shutdown(NyanchuEngine* engine) {
    reinterpret_cast<nyanchu::Engine*>(engine)->shutdown();
}

bool nyanchu_engine_is_running(NyanchuEngine* engine) {
    return reinterpret_cast<nyanchu::Engine*>(engine)->isRunning();
}

void nyanchu_engine_poll_events(NyanchuEngine* engine) {
    reinterpret_cast<nyanchu::Engine*>(engine)->pollEvents();
}

void nyanchu_engine_begin_frame(NyanchuEngine* engine) {
    reinterpret_cast<nyanchu::Engine*>(engine)->beginFrame();
}

void nyanchu_engine_end_frame(NyanchuEngine* engine) {
    reinterpret_cast<nyanchu::Engine*>(engine)->endFrame();
}

void nyanchu_engine_draw_mesh(NyanchuEngine* engine, const char* mesh_name) {
    reinterpret_cast<nyanchu::Engine*>(engine)->getRenderer().drawMesh(mesh_name);
}

}
