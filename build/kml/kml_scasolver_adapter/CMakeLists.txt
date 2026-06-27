cmake_minimum_required(VERSION 3.14.1)
project(SOLVER C)
set(HYPRE_LIB_NAME HYPRE_kp)
set(PETSC_LIB_NAME petsc_kp)
set(DMUMPS_LIB_NAME dmumps_kp)

message(STATUS "Hypre lib name : ${HYPRE_LIB_NAME}")
message(STATUS "Petsc lib name : ${PETSC_LIB_NAME}")
message(STATUS "DMUMPS lib name : ${DMUMPS_LIB_NAME}")
message(STATUS "Kscasolver lib path : ${KSCASOLVER_PATH}")

find_package(MPI REQUIRED)

if(NOT SOLVER_FLOAT_TYPE)
    set(SOLVER_FLOAT_TYPE double)
endif()

include_directories("${CMAKE_CURRENT_SOURCE_DIR}/include")
include_directories(${MPI_INCLUDE_PATH})
include_directories("${KSCASOLVER_PATH}/../include")
link_directories(MPI::MPI_C)

if(${SOLVER_FLOAT_TYPE} STREQUAL "double")
    message(STATUS "Date type: double")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -DHYPRE_DOUBLE")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -DPETSC_DOUBLE")
    set(HYPRE_LIB_OUT "${HYPRE_LIB_NAME}")
    set(PETSC_LIB_OUT "${PETSC_LIB_NAME}")
    set(DMUMPS_LIB_OUT "${DMUMPS_LIB_NAME}")
else()
    message(STATUS "Date type: float")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -DHYPRE_SINGLE")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -DPETSC_SINGLE")
    set(HYPRE_LIB_OUT "${HYPRE_LIB_NAME}")
    set(PETSC_LIB_OUT "${PETSC_LIB_NAME}")
    set(DMUMPS_LIB_OUT "${DMUMPS_LIB_NAME}")
endif()

set(CMAKE_SHARED_LINKER_FLAGS "-lm")

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O3 -pipe")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -Wextra -Wfloat-equal -Wshadow -Wformat=2")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fPIC -fpie -fstack-protector-strong")

set(INSTALL_PATH ${CMAKE_CURRENT_SOURCE_DIR}/output)
set(hypre_src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/hypre_kunpeng.c)

set(petsc_src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/petsc_kunpeng.c)

set(dmumps_src
    ${CMAKE_CURRENT_SOURCE_DIR}/src/dmumps_kunpeng.c)

add_library(${HYPRE_LIB_OUT} SHARED ${hypre_src})
add_library(${PETSC_LIB_OUT} SHARED ${petsc_src})
add_library(${DMUMPS_LIB_OUT} SHARED ${dmumps_src})
install(TARGETS ${HYPRE_LIB_OUT} LIBRARY DESTINATION ${INSTALL_PATH})
install(TARGETS ${PETSC_LIB_OUT} LIBRARY DESTINATION ${INSTALL_PATH})
install(TARGETS ${DMUMPS_LIB_OUT} LIBRARY DESTINATION ${INSTALL_PATH})