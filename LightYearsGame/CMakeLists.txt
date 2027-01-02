# add files to target
add_executable(${LIGHT_YEARS_GAME_TARGET_NAME}
    ${CMAKE_CURRENT_SOURCE_DIR}/include/GameFramework/GameApplication.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/GameFramework/GameApplication.cpp

    ${CMAKE_CURRENT_SOURCE_DIR}/include/Spaceship/Spaceship.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Spaceship/Spaceship.cpp

    ${CMAKE_CURRENT_SOURCE_DIR}/include/Player/PlayerSpaceship.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Player/PlayerSpaceship.cpp

    ${CMAKE_CURRENT_SOURCE_DIR}/include/Weapon/Bullet.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Weapon/Bullet.cpp

    ${CMAKE_CURRENT_SOURCE_DIR}/include/Weapon/Shooter.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Weapon/Shooter.cpp

    ${CMAKE_CURRENT_SOURCE_DIR}/include/Weapon/BulletShooter.h
    ${CMAKE_CURRENT_SOURCE_DIR}/src/Weapon/BulletShooter.cpp
    )

# adding include directory 
target_include_directories(${LIGHT_YEARS_GAME_TARGET_NAME} PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# linking libraries
target_link_libraries(${LIGHT_YEARS_GAME_TARGET_NAME} PUBLIC ${LIGHT_YEARS_ENGINE_TARGET_NAME})

# function to copy lib DLL files to executable folder after building
function(CopyLibDirToTarget LIB_NAME TARGET_NAME)
add_custom_command(TARGET ${TARGET_NAME}
        POST_BUILD
        COMMAND
        ${CMAKE_COMMAND} -E copy_directory
        $<TARGET_FILE_DIR:${LIB_NAME}>
        $<TARGET_FILE_DIR:${TARGET_NAME}>
    )
endfunction()

# CopyLibDirToTarget(${LIGHT_YEARS_ENGINE_TARGET_NAME} ${LIGHT_YEARS_GAME_TARGET_NAME}) # Needed in windows

# setup for assets path and config files
set(RESOURCE_FOLDER_NAME "assets")
set(RESOURCE_SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/${RESOURCE_FOLDER_NAME}")

add_custom_command(
    TARGET ${LIGHT_YEARS_GAME_TARGET_NAME}
    POST_BUILD
    COMMAND
    ${CMAKE_COMMAND} -E copy_directory
    ${RESOURCE_SRC_DIR}
    $<TARGET_FILE_DIR:${LIGHT_YEARS_GAME_TARGET_NAME}>/${RESOURCE_FOLDER_NAME}
)

configure_file(
    "config.h.in"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/config.h" ESCAPE_QUOTES
)