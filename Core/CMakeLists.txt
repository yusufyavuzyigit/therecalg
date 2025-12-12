add_library(RecAlgCore
    src/EventType.cpp
    src/Recommender.cpp
)

target_include_directories(RecAlgCore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)