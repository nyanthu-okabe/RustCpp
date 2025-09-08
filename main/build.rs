use std::env;
use std::path::PathBuf;

fn main() {
    // Build the C++ engine using the cmake crate
    let dst = cmake::Config::new("../engine")
        .define("CMAKE_BUILD_TYPE", "Release")
        .build();

    // Tell cargo to look for native libraries in the build directory
    // The cmake crate puts the library in dst/lib
    println!("cargo:rustc-link-search=native={}/build/lib", dst.display());

    // Link the static library
    println!("cargo:rustc-link-lib=static=nyanthu_engine");
    println!("cargo:rustc-link-lib=static=bgfx");
    println!("cargo:rustc-link-lib=static=bimg");
    println!("cargo:rustc-link-lib=static=bx");
    println!("cargo:rustc-link-lib=static=glfw3");
    println!("cargo:rustc-link-lib=static=flecs_static");

    // Link the C++ standard library
    println!("cargo:rustc-link-lib=c++");

    // Link macOS frameworks required by the engine
    println!("cargo:rustc-link-lib=framework=Cocoa");
    println!("cargo:rustc-link-lib=framework=Metal");
    println!("cargo:rustc-link-lib=framework=QuartzCore");
    println!("cargo:rustc-link-lib=framework=MetalKit");
    println!("cargo:rustc-link-lib=framework=IOKit");
    println!("cargo:rustc-link-lib=framework=CoreFoundation");
    println!("cargo:rustc-link-lib=framework=CoreVideo");

    // Tell cargo to invalidate the built crate whenever the C API header changes
    println!("cargo:rerun-if-changed=../engine/engine/include/nyanchu/c_api.h");

    // Generate the bindings
    let bindings = bindgen::Builder::default()
        .header("../engine/engine/include/nyanchu/c_api.h")
        .parse_callbacks(Box::new(bindgen::CargoCallbacks::new()))
        .generate()
        .expect("Unable to generate bindings");

    // Write the bindings to the $OUT_DIR/bindings.rs file.
    let out_path = PathBuf::from(env::var("OUT_DIR").unwrap());
    bindings
        .write_to_file(out_path.join("bindings.rs"))
        .expect("Couldn't write bindings!");
}
