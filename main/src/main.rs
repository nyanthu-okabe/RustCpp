#![allow(non_upper_case_globals)]
#![allow(non_camel_case_types)]
#![allow(non_snake_case)]

include!(concat!(env!("OUT_DIR"), "/bindings.rs"));

fn main() {
    println!("Starting engine from Rust...");

    // All C-API calls are unsafe
    unsafe {
        let engine = nyanchu_engine_create();
        if engine.is_null() {
            panic!("Failed to create nyanchu engine");
        }

        if !nyanchu_engine_init(engine) {
            panic!("Failed to initialize nyanchu engine");
        }

        while nyanchu_engine_is_running(engine) {
            nyanchu_engine_poll_events(engine);
            nyanchu_engine_begin_frame(engine);

            // Game logic and rendering calls would go here.
            let mesh_name = std::ffi::CString::new("cube.obj").unwrap();
            nyanchu_engine_draw_mesh(engine, mesh_name.as_ptr());

            nyanchu_engine_end_frame(engine);
        }

        nyanchu_engine_shutdown(engine);
        nyanchu_engine_destroy(engine);
    }

    println!("Engine shut down.");
}