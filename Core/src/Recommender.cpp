#include "Recommender.h"

#include <iostream>
#include <algorithm>
#include <map>
#include <vector>
#include <chrono>

Recommender::Recommender(uint8_t how_many)
    : m_rec_count(how_many)
{
    CreateDummy();
    Recommend();
}

Recommender::~Recommender()
{
}

void Recommender::Recommend()
{
    auto start_time = std::chrono::high_resolution_clock::now();

    // User profile (choose interests and audience here)
    TargetAudience user_audience = TargetAudience::Yetiskin;
    std::vector<Tag> user_interests = {Tag::AI, Tag::Film};

    // Print all available events
    std::cout << "=== ALL AVAILABLE EVENTS ===\n\n";
    for (size_t i = 0; i < m_events.size(); ++i)
    {
        std::cout << "[" << i << "] ";
        m_events[i].print_event_data();
    }

    // Print user specifications
    std::cout << "\n=== USER SPECIFICATIONS ===\n";
    std::cout << "Target Audience: " << TargetAudienceToString(user_audience) << "\n";
    std::cout << "Interests: " << TagToString(user_interests[0]) << ", " << TagToString(user_interests[1]) << "\n\n";

    // Similarity graph: related tags earn partial credit
    const std::map<Tag, std::vector<std::pair<Tag, float>>> related = {
        {Tag::Film, {{Tag::Theater, 0.6f}, {Tag::Photography, 0.35f}, {Tag::Culture, 0.2f}}},
        {Tag::AI, {{Tag::MachineLearning, 0.7f}, {Tag::DataScience, 0.6f}, {Tag::Robotics, 0.45f}, {Tag::Cloud, 0.2f}}},
        {Tag::Robotics, {{Tag::AI, 0.45f}, {Tag::Electronics, 0.6f}}},
        {Tag::Theater, {{Tag::Film, 0.6f}}},
        {Tag::Photography, {{Tag::Film, 0.35f}}}
    };

    auto contains_interest = [&user_interests](Tag t)
    {
        return std::find(user_interests.begin(), user_interests.end(), t) != user_interests.end();
    };

    struct ScoredEvent
    {
        size_t index;
        float score;
    };

    std::vector<ScoredEvent> scored;
    scored.reserve(m_events.size());

    const float base_points = 10.0f;      // direct interest match
    const float min_score_to_keep = 0.1f; // drop events with no affinity

    for (size_t i = 0; i < m_events.size(); ++i)
    {
        const Event& ev = m_events[i];

        // Audience gate: skip events not meant for this user
        if (ev.get_target_audience() != user_audience)
        {
            continue;
        }

        float score = 0.0f;

        for (Tag tag : ev.get_tags())
        {
            if (contains_interest(tag))
            {
                score += base_points;
                continue;
            }

            // partial credit from similar tags
            for (Tag interest : user_interests)
            {
                auto it = related.find(interest);
                if (it == related.end()) continue;

                for (const auto& rel : it->second)
                {
                    if (rel.first == tag)
                    {
                        score += base_points * rel.second;
                        break;
                    }
                }
            }
        }

        if (score >= min_score_to_keep)
        {
            scored.push_back({i, score});
        }
    }

    std::sort(scored.begin(), scored.end(), [](const ScoredEvent& a, const ScoredEvent& b)
    {
        return a.score > b.score;
    });

    size_t take = std::min(static_cast<size_t>(m_rec_count), scored.size());

    auto end_time = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time);

    std::cout << "=== TOP RECOMMENDATIONS (" << take << ") ===\n\n";
    for (size_t k = 0; k < take; ++k)
    {
        std::cout << "[Score: " << scored[k].score << "] ";
        m_events[scored[k].index].print_event_data();
    }

    std::cout << "\n=== ALGORITHM TIMING ===\n";
    std::cout << "Time elapsed: " << duration.count() / 1000.0 << " milliseconds\n";
}

void Recommender::CreateDummy()
{
    m_events.reserve(45);

    m_events.emplace_back(Event("AI Workshop Basics", Category::Workshop, TargetAudience::Ogrenci, Topic::Teknoloji, 0.0f, {Tag::AI, Tag::Coding}));
    m_events.emplace_back(Event("Robotics 101", Category::Workshop, TargetAudience::Ogrenci, Topic::Teknoloji, 15.0f, {Tag::Robotics, Tag::Electronics}));
    m_events.emplace_back(Event("Cloud Kickoff", Category::Workshop, TargetAudience::Yetiskin, Topic::Teknoloji, 10.0f, {Tag::Cloud, Tag::IoT}));
    m_events.emplace_back(Event("Cybersecurity Evening", Category::Meeting, TargetAudience::Yetiskin, Topic::Teknoloji, 12.0f, {Tag::Cybersecurity, Tag::Ethics}));
    m_events.emplace_back(Event("History Salon", Category::Meeting, TargetAudience::Yetiskin, Topic::KulturVeSanat, 8.0f, {Tag::History, Tag::Culture}));
    m_events.emplace_back(Event("Painting for Beginners", Category::Workshop, TargetAudience::Cocuk, Topic::KulturVeSanat, 5.0f, {Tag::Painting}));
    m_events.emplace_back(Event("Music Theory Jam", Category::Workshop, TargetAudience::Ogrenci, Topic::KulturVeSanat, 7.0f, {Tag::Music}));
    m_events.emplace_back(Event("Philosophy Night", Category::Meeting, TargetAudience::Yetiskin, Topic::KulturVeSanat, 4.0f, {Tag::Philosophy}));
    m_events.emplace_back(Event("Fitness Bootcamp", Category::Workshop, TargetAudience::Yetiskin, Topic::Spor, 9.0f, {Tag::Fitness, Tag::Nutrition}));
    m_events.emplace_back(Event("Biology Insights", Category::Conference, TargetAudience::Ogrenci, Topic::Bilim, 20.0f, {Tag::Biology, Tag::Chemistry}));
    m_events.emplace_back(Event("Chemistry Lab Tour", Category::Workshop, TargetAudience::Ogrenci, Topic::Bilim, 18.0f, {Tag::Chemistry}));
    m_events.emplace_back(Event("Space Explorers", Category::Conference, TargetAudience::Cocuk, Topic::Bilim, 6.0f, {Tag::Space, Tag::Astronomy}));
    m_events.emplace_back(Event("Neuroscience Today", Category::Conference, TargetAudience::Yetiskin, Topic::Bilim, 25.0f, {Tag::Neuroscience}));
    m_events.emplace_back(Event("Theater Improv", Category::Workshop, TargetAudience::Ogrenci, Topic::KulturVeSanat, 6.0f, {Tag::Theater}));
    m_events.emplace_back(Event("Film Critique Club", Category::Meeting, TargetAudience::Yetiskin, Topic::KulturVeSanat, 3.0f, {Tag::Film}));
    m_events.emplace_back(Event("Design Sprint", Category::Workshop, TargetAudience::Yetiskin, Topic::Teknoloji, 14.0f, {Tag::Design, Tag::UXUI}));
    m_events.emplace_back(Event("Photography Walk", Category::Meeting, TargetAudience::Yetiskin, Topic::KulturVeSanat, 5.0f, {Tag::Photography}));
    m_events.emplace_back(Event("Cultural Exchange", Category::Meeting, TargetAudience::Yetiskin, Topic::KulturVeSanat, 2.0f, {Tag::Culture, Tag::Linguistics}));
    m_events.emplace_back(Event("Literature Circle", Category::Meeting, TargetAudience::Yetiskin, Topic::KulturVeSanat, 2.0f, {Tag::Literature}));
    m_events.emplace_back(Event("Environment Summit", Category::Conference, TargetAudience::Yetiskin, Topic::Bilim, 30.0f, {Tag::Environment, Tag::Ecology}));
    m_events.emplace_back(Event("Ecology Field Day", Category::Workshop, TargetAudience::Ogrenci, Topic::Bilim, 9.0f, {Tag::Ecology, Tag::Geography}));
    m_events.emplace_back(Event("Machine Learning Intro", Category::Workshop, TargetAudience::Ogrenci, Topic::Teknoloji, 16.0f, {Tag::MachineLearning, Tag::DataScience}));
    m_events.emplace_back(Event("Data Science Breakfast", Category::Meeting, TargetAudience::Yetiskin, Topic::Teknoloji, 8.0f, {Tag::DataScience}));
    m_events.emplace_back(Event("Gaming Night", Category::Meeting, TargetAudience::Ogrenci, Topic::Spor, 3.0f, {Tag::Gaming}));
    m_events.emplace_back(Event("AR/VR Demo", Category::Workshop, TargetAudience::Ogrenci, Topic::Teknoloji, 13.0f, {Tag::ARVR}));
    m_events.emplace_back(Event("Psychology Talks", Category::Conference, TargetAudience::Yetiskin, Topic::Bilim, 21.0f, {Tag::Psychology}));
    m_events.emplace_back(Event("Sociology Forum", Category::Meeting, TargetAudience::Yetiskin, Topic::Bilim, 4.0f, {Tag::Sociology}));
    m_events.emplace_back(Event("Mathematics Meetup", Category::Meeting, TargetAudience::Ogrenci, Topic::Bilim, 0.0f, {Tag::Mathematics}));
    m_events.emplace_back(Event("Physics Playground", Category::Workshop, TargetAudience::Cocuk, Topic::Bilim, 5.0f, {Tag::Physics}));
    m_events.emplace_back(Event("Architecture Walk", Category::Meeting, TargetAudience::Yetiskin, Topic::KulturVeSanat, 7.0f, {Tag::Architecture}));
    m_events.emplace_back(Event("Electronics Bench", Category::Workshop, TargetAudience::Ogrenci, Topic::Teknoloji, 9.0f, {Tag::Electronics}));
    m_events.emplace_back(Event("IoT in Practice", Category::Workshop, TargetAudience::Yetiskin, Topic::Teknoloji, 12.0f, {Tag::IoT, Tag::Cloud}));
    m_events.emplace_back(Event("Blockchain Basics", Category::Workshop, TargetAudience::Yetiskin, Topic::Teknoloji, 15.0f, {Tag::Blockchain}));
    m_events.emplace_back(Event("AI Ethics", Category::Meeting, TargetAudience::Yetiskin, Topic::Teknoloji, 5.0f, {Tag::AI, Tag::Ethics}));
    m_events.emplace_back(Event("Nutrition for Kids", Category::Workshop, TargetAudience::Cocuk, Topic::Spor, 3.0f, {Tag::Nutrition}));
    m_events.emplace_back(Event("Sports Science Lab", Category::Workshop, TargetAudience::Ogrenci, Topic::Spor, 8.0f, {Tag::SportsScience}));
    m_events.emplace_back(Event("Dance Basics", Category::Workshop, TargetAudience::Cocuk, Topic::KulturVeSanat, 4.0f, {Tag::Dance}));
    m_events.emplace_back(Event("Astronomy Night", Category::Meeting, TargetAudience::Ogrenci, Topic::Bilim, 6.0f, {Tag::Astronomy}));
    m_events.emplace_back(Event("Anthropology Forum", Category::Conference, TargetAudience::Yetiskin, Topic::KulturVeSanat, 18.0f, {Tag::Anthropology}));
    m_events.emplace_back(Event("Linguistics Lab", Category::Workshop, TargetAudience::Ogrenci, Topic::KulturVeSanat, 6.0f, {Tag::Linguistics}));
    m_events.emplace_back(Event("Geography Quiz", Category::Meeting, TargetAudience::Cocuk, Topic::Bilim, 2.0f, {Tag::Geography}));
    m_events.emplace_back(Event("UX/UI Showcase", Category::Conference, TargetAudience::Yetiskin, Topic::Teknoloji, 19.0f, {Tag::UXUI}));
    m_events.emplace_back(Event("Mobile Dev Camp", Category::Workshop, TargetAudience::Ogrenci, Topic::Teknoloji, 14.0f, {Tag::MobileDevelopment}));
    m_events.emplace_back(Event("Web Dev Jam", Category::Workshop, TargetAudience::Ogrenci, Topic::Teknoloji, 13.0f, {Tag::WebDevelopment}));
    m_events.emplace_back(Event("Culture & Literature", Category::Meeting, TargetAudience::Yetiskin, Topic::KulturVeSanat, 3.0f, {Tag::Culture, Tag::Literature}));
}
