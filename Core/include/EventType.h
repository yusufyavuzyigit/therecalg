#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <initializer_list>

#define FREE 0

enum class Category : uint8_t
{
    Workshop = 0,
    Meeting = 1,
    Conference = 2,
    Other = 3
};

enum class Topic : uint8_t
{
    Teknoloji = 0,
    Bilim = 1,
    KulturVeSanat = 2,
    Spor = 3
};

enum class TargetAudience : uint8_t
{
    Cocuk = 0,
    Ogrenci = 1,
    Yetiskin = 2
};

enum class Tag : uint16_t
{
    AI = 0,
    Robotics = 1,
    Coding = 2,
    Cloud = 3,
    Cybersecurity = 4,
    History = 5,
    Painting = 6,
    Music = 7,
    Philosophy = 8,
    Fitness = 9,
    Biology = 10,
    Chemistry = 11,
    Space = 12,
    Neuroscience = 13,
    Theater = 14,
    Film = 15,
    Design = 16,
    Photography = 17,
    Culture = 18,
    Literature = 19,
    Environment = 20,
    Ecology = 21,
    MachineLearning = 22,
    DataScience = 23,
    Startup = 24,
    Investing = 25,
    Marketing = 26,
    Leadership = 27,
    Gaming = 28,
    ARVR = 29,
    Psychology = 30,
    Sociology = 31,
    Mathematics = 32,
    Physics = 33,
    Architecture = 34,
    Electronics = 35,
    IoT = 36,
    Blockchain = 37,
    Ethics = 38,
    Meditation = 39,
    Nutrition = 40,
    SportsScience = 41,
    Dance = 42,
    Astronomy = 43,
    Anthropology = 44,
    Linguistics = 45,
    Geography = 46,
    UXUI = 47,
    MobileDevelopment = 48,
    WebDevelopment = 49
};

// Helper functions to convert enums to strings
inline std::string CategoryToString(Category cat)
{
    switch(cat)
    {
        case Category::Workshop: return "Workshop";
        case Category::Meeting: return "Meeting";
        case Category::Conference: return "Conference";
        case Category::Other: return "Other";
        default: return "Unknown";
    }
}

inline std::string TopicToString(Topic topic)
{
    switch(topic)
    {
        case Topic::Teknoloji: return "Teknoloji";
        case Topic::Bilim: return "Bilim";
        case Topic::KulturVeSanat: return "Kültür ve Sanat";
        case Topic::Spor: return "Spor";
        default: return "Unknown";
    }
}

inline std::string TargetAudienceToString(TargetAudience audience)
{
    switch(audience)
    {
        case TargetAudience::Cocuk: return "Çocuk";
        case TargetAudience::Ogrenci: return "Öğrenci";
        case TargetAudience::Yetiskin: return "Yetişkin";
        default: return "Unknown";
    }
}

inline std::string TagToString(Tag tag)
{
    switch(tag)
    {
        case Tag::AI: return "AI";
        case Tag::Robotics: return "Robotics";
        case Tag::Coding: return "Coding";
        case Tag::Cloud: return "Cloud";
        case Tag::Cybersecurity: return "Cybersecurity";
        case Tag::History: return "History";
        case Tag::Painting: return "Painting";
        case Tag::Music: return "Music";
        case Tag::Philosophy: return "Philosophy";
        case Tag::Fitness: return "Fitness";
        case Tag::Biology: return "Biology";
        case Tag::Chemistry: return "Chemistry";
        case Tag::Space: return "Space";
        case Tag::Neuroscience: return "Neuroscience";
        case Tag::Theater: return "Theater";
        case Tag::Film: return "Film";
        case Tag::Design: return "Design";
        case Tag::Photography: return "Photography";
        case Tag::Culture: return "Culture";
        case Tag::Literature: return "Literature";
        case Tag::Environment: return "Environment";
        case Tag::Ecology: return "Ecology";
        case Tag::MachineLearning: return "MachineLearning";
        case Tag::DataScience: return "DataScience";
        case Tag::Startup: return "Startup";
        case Tag::Investing: return "Investing";
        case Tag::Marketing: return "Marketing";
        case Tag::Leadership: return "Leadership";
        case Tag::Gaming: return "Gaming";
        case Tag::ARVR: return "ARVR";
        case Tag::Psychology: return "Psychology";
        case Tag::Sociology: return "Sociology";
        case Tag::Mathematics: return "Mathematics";
        case Tag::Physics: return "Physics";
        case Tag::Architecture: return "Architecture";
        case Tag::Electronics: return "Electronics";
        case Tag::IoT: return "IoT";
        case Tag::Blockchain: return "Blockchain";
        case Tag::Ethics: return "Ethics";
        case Tag::Meditation: return "Meditation";
        case Tag::Nutrition: return "Nutrition";
        case Tag::SportsScience: return "SportsScience";
        case Tag::Dance: return "Dance";
        case Tag::Astronomy: return "Astronomy";
        case Tag::Anthropology: return "Anthropology";
        case Tag::Linguistics: return "Linguistics";
        case Tag::Geography: return "Geography";
        case Tag::UXUI: return "UXUI";
        case Tag::MobileDevelopment: return "MobileDevelopment";
        case Tag::WebDevelopment: return "WebDevelopment";
        default: return "Unknown";
    }
}

class Event
{
private:
    std::string m_name;
    Category m_category;
    TargetAudience m_target_audience;
    Topic m_topic;
    float m_price;
    std::vector<Tag> m_tags;


public:
    Event(std::string name, Category category, TargetAudience target_audience, Topic topic, float price, std::initializer_list<Tag> t);
    ~Event();

    std::string get_name() const {return m_name;}
    Category get_category() const {return m_category;}
    TargetAudience get_target_audience() const {return m_target_audience;}
    Topic get_topic() const {return m_topic;}
    float get_price() const {return m_price;}
    const std::vector<Tag>& get_tags() const {return m_tags;}
    void print_event_data();
};


