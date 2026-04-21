cmake_minimum_required(VERSION 3.16)
project(watch NONE)

set(SKETCH_DIR  "${CMAKE_CURRENT_SOURCE_DIR}")
set(SKETCH_FILE "${SKETCH_DIR}/watch.ino")
set(BUILD_DIR   "${CMAKE_CURRENT_BINARY_DIR}/build")
set(FQBN        "esp32:esp32:esp32c3:CDCOnBoot=cdc")
set(PORT        "/dev/ttyACM0")

find_program(ARDUINO_CLI arduino-cli REQUIRED)

add_custom_target(compile
    COMMAND ${ARDUINO_CLI} compile
            --fqbn ${FQBN}
            --build-path ${BUILD_DIR}
            ${SKETCH_DIR}
    WORKING_DIRECTORY ${SKETCH_DIR}
    COMMENT "Compiling ${SKETCH_FILE} for ${FQBN}"
    VERBATIM
)

add_custom_target(upload
    COMMAND ${ARDUINO_CLI} upload
            --fqbn ${FQBN}
            --port ${PORT}
            --input-dir ${BUILD_DIR}
            ${SKETCH_DIR}
    WORKING_DIRECTORY ${SKETCH_DIR}
    COMMENT "Uploading to ${PORT}"
    VERBATIM
)
add_dependencies(upload compile)

add_custom_target(monitor
    COMMAND ${ARDUINO_CLI} monitor
            --port ${PORT}
            --fqbn ${FQBN}
            --config baudrate=115200
    COMMENT "Opening serial monitor on ${PORT}"
    VERBATIM
    USES_TERMINAL
)

add_custom_target(clean-build
    COMMAND ${CMAKE_COMMAND} -E rm -rf ${BUILD_DIR}
    COMMENT "Removing ${BUILD_DIR}"
)

add_custom_target(build ALL DEPENDS compile)
