cmake_minimum_required(VERSION 4.0)
project(CLionProjects)

set(CMAKE_CXX_STANDARD 26)

add_executable(CLionProjects main.cpp
        Cliente.cpp
        Cliente.h
        listclients.h
        banco.h
        listclient.cpp
        banco.cpp
        conta.h
        perdados.h
        qs.h)
