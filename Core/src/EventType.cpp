#include "EventType.h"
#include <iostream>

Event::Event(std::string name, Category category, TargetAudience target_audience, Topic topic, float price, std::initializer_list<Tag> t)
: m_name(std::move(name)), m_category(category), 
    m_target_audience(target_audience), m_topic(topic),
    m_price(price), m_tags(t)
{
}

Event::~Event()
{
}

void Event::print_event_data()
{
    std::cout << m_name << std::endl;

    std::cout << "\t"
              << "Category: " << CategoryToString(m_category) << " | "
              << "Topic: " << TopicToString(m_topic) << " | "
              << "Audience: " << TargetAudienceToString(m_target_audience) << " | "
              << "Price: " << m_price << " | "
              << "Tags: ";

    if (m_tags.empty())
    {
        std::cout << "None";
    }
    else
    {
        for (size_t i = 0; i < m_tags.size(); ++i)
        {
            std::cout << TagToString(m_tags[i]);
            if (i + 1 < m_tags.size())
            {
                std::cout << ", ";
            }
        }
    }

    std::cout << std::endl;
}
