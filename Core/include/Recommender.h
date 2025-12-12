#pragma once

#include "EventType.h"
#include <vector>

class Recommender
{
private:
    std::vector<Event> m_events;
    uint8_t m_rec_count;
    void Recommend();
    void CreateDummy();
public:
    Recommender(uint8_t how_many);
    ~Recommender();

    
};


