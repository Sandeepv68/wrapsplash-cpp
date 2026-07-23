from conan import ConanFile
from conan.tools.cmake import CMake, CMakeToolchain, cmake_layout
from conan.tools.files import copy
import os


class WrapsplashConan(ConanFile):
    name = "wrapsplash-cpp"
    version = "1.0.0"
    license = "MIT"
    url = "https://github.com/Sandeepv68/wrapsplash-cpp"
    homepage = "https://github.com/Sandeepv68/wrapsplash-cpp"
    description = "A C++17 wrapper for the Unsplash API"
    topics = ("unsplash", "api", "wrapper", "photos")
    settings = "os", "compiler", "build_type", "arch"
    options = {"shared": [True, False], "fPIC": [True, False]}
    default_options = {"shared": False, "fPIC": True}
    exports_sources = "CMakeLists.txt", "include/*", "src/*", "cmake/*"

    def requirements(self):
        self.requires("curl/8.5.0")
        self.requires("nlohmann_json/3.11.3")
        self.requires("openssl/3.2.0")

    def layout(self):
        cmake_layout(self)

    def generate(self):
        tc = CMakeToolchain(self)
        tc.generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()

    def package(self):
        copy(self, "LICENSE", dst="licenses", src=self.source_folder)
        copy(self, "*.hpp", dst=os.path.join("include", "wrapsplash"),
             src=os.path.join(self.source_folder, "include", "wrapsplash"))
        copy(self, "*.h", dst=os.path.join("include", "wrapsplash"),
             src=os.path.join(self.source_folder, "include", "wrapsplash"))
        copy(self, "*.lib", dst="lib", keep_path=False)
        copy(self, "*.dll", dst="bin", keep_path=False)
        copy(self, "*.dylib*", dst="lib", keep_path=False)
        copy(self, "*.so", dst="lib", keep_path=False)
        copy(self, "*.a", dst="lib", keep_path=False)
        cmake = CMake(self)
        cmake.install()

    def package_info(self):
        self.cpp_info.libs = ["wrapsplash++"]
        self.cpp_info.includedirs = ["include"]
        self.cpp_info.requires = ["curl::curl", "nlohmann_json::nlohmann_json", "openssl::crypto"]
