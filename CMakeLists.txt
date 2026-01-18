cmake_minimum_required(VERSION 3.20)
project(UnifiedGTFS)

set(CMAKE_CXX_STANDARD 20)

# find dependencies
find_package(Protobuf REQUIRED)
find_package(CURL REQUIRED)

# protobuf generation
protobuf_generate_cpp(PROTO_SRCS PROTO_HDRS proto/gtfs-realtime.proto)

add_executable(unified_gtfs 
    src/main.cpp 
    ${PROTO_SRCS} 
    ${PROTO_HDRS}
)

target_link_libraries(unified_gtfs 
    PRIVATE 
    protobuf::libprotobuf 
    CURL::libcurl
)