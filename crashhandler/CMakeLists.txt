set(TARGET_NAME crashhandler)

# Find required Qt packages
find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

# Find source files
file(GLOB_RECURSE SOURCES "*.cpp")
file(GLOB_RECURSE HEADERS "*.h")

# Create library
add_library(${TARGET_NAME} SHARED ${SOURCES} ${HEADERS})

# Add definitions
target_compile_definitions(${TARGET_NAME} PRIVATE 
    CRASHHANDLER_LIBRARY
    QT_DEPRECATED_WARNINGS
)

# Link Qt libraries and dependencies
target_link_libraries(${TARGET_NAME} PRIVATE
    Qt6::Core
    Qt6::Gui
    Qt6::Widgets
    utils
)

# Add breakpad if found
if(unofficial-breakpad_FOUND)
    target_link_libraries(${TARGET_NAME} PRIVATE unofficial::breakpad::libbreakpad)
endif()

# Include directories
target_include_directories(${TARGET_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${PROJECT_SOURCE_DIR}
)

# Set output properties for Windows
if(WIN32)
    set_target_properties(${TARGET_NAME} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${BIN_OUTPUT_PATH}
        LIBRARY_OUTPUT_DIRECTORY ${LIB_OUTPUT_PATH}
        ARCHIVE_OUTPUT_DIRECTORY ${LIB_OUTPUT_PATH}
    )
else()
    # For Unix-like systems
    set_target_properties(${TARGET_NAME} PROPERTIES
        LIBRARY_OUTPUT_DIRECTORY ${LIB_OUTPUT_PATH}
        ARCHIVE_OUTPUT_DIRECTORY ${LIB_OUTPUT_PATH}
    )
endif()

# Install targets
install(TARGETS ${TARGET_NAME}
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin
)
