cmake_minimum_required(VERSION 3.20)
project(credvault_post_analytics VERSION 0.1.0 LANGUAGES CXX)

find_package(CURL REQUIRED)
find_package(nlohmann_json 3.10 REQUIRED)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

add_library(post_analytics src/post_analytics.cpp)
add_library(CredVault::post_analytics ALIAS post_analytics)
target_include_directories(post_analytics PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)
target_compile_features(post_analytics PUBLIC cxx_std_17)
target_link_libraries(post_analytics PUBLIC CURL::libcurl nlohmann_json::nlohmann_json)

set_target_properties(post_analytics PROPERTIES EXPORT_NAME post_analytics)

install(TARGETS post_analytics
    EXPORT CredVaultPostAnalyticsTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(EXPORT CredVaultPostAnalyticsTargets
    FILE CredVaultPostAnalyticsTargets.cmake
    NAMESPACE CredVault::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/PostAnalyticsCpp
)

configure_package_config_file(
    cmake/PostAnalyticsCppConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/PostAnalyticsCppConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/PostAnalyticsCpp
)
write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/PostAnalyticsCppConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)
install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/PostAnalyticsCppConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/PostAnalyticsCppConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/PostAnalyticsCpp
)
