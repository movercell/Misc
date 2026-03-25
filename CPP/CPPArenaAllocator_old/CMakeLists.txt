cmake_minimum_required(VERSION 3.15...4.0)

project(CPPARENAALLOCATOR VERSION 1.0
                  DESCRIPTION "Very nice project"
		  LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
	
add_executable(cpparenaallocatortest
	testing/test.cpp
	testing/impl.cpp
	)

