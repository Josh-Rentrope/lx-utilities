# Set project name
project (LX-1)
# Define target name
set (TARGET_NAME LX-1)
######################################
# Set minimum version
cmake_minimum_required (VERSION 2.8.6)
if (COMMAND cmake_policy)
    cmake_policy (SET CMP0003 NEW)
    if (CMAKE_VERSION VERSION_GREATER 2.8.12 OR CMAKE_VERSION VERSION_EQUAL 2.8.12)
        # INTERFACE_LINK_LIBRARIES defines the link interface
        cmake_policy (SET CMP0022 NEW)
    endif ()
    if (CMAKE_VERSION VERSION_GREATER 3.0.0 OR CMAKE_VERSION VERSION_EQUAL 3.0.0)
        # Disallow use of the LOCATION target property - therefore we set to OLD as we still need it
        cmake_policy (SET CMP0026 OLD)
        # MACOSX_RPATH is enabled by default
        cmake_policy (SET CMP0042 NEW)
    endif ()
endif ()

# Activate C++11
add_compile_options ("-std=c++11")


# Set CMake modules search path
set (CMAKE_MODULE_PATH ${CMAKE_SOURCE_DIR}/CMake/Modules)

#CUSTOM HERE

find_package(OpenCV 3 REQUIRED PATHS "/usr/local/opencv3/")
include_directories(${OpenCV_INCLUDE_DIRS})


#Boosted
find_package (Threads)
find_package(Boost REQUIRED COMPONENTS)
include_directories(${Boost_INCLUDE_DIRS})
link_directories(${Boost_LIBRARY_DIRS})

include_directories(${CMAKE_SOURCE_DIR}/include)
include_directories(${CMAKE_SOURCE_DIR}/src)

##add_subdirectory(src)
##add_subdirectory(include)

# Setup target with resource copying

#Math Defines For Slam
add_definitions(-DM_PI=3.14159265)

add_executable (LX-1 main.cpp src/CPPPiece.cpp) 


find_package(Pangolin REQUIRED)
target_link_libraries(LX-1 /usr/local/lib/libpangolin.so)

target_include_directories(LX-1 PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)
target_include_directories(LX-1 PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
)
target_link_libraries(LX-1 ${OpenCV_LIBS})



if(THREADS_HAVE_PTHREAD_ARG)
  target_compile_options(LX-1 PUBLIC "-pthread")
endif()
if(CMAKE_THREAD_LIBS_INIT)
  target_link_libraries(LX-1 "${CMAKE_THREAD_LIBS_INIT}")
endif()
target_link_libraries(LX-1 ${Boost_LIBRARIES})
target_link_libraries(LX-1 boost_system boost_thread)


include_directories(${CURL_INCLUDE_DIRS})
target_link_libraries(LX-1 curl)
