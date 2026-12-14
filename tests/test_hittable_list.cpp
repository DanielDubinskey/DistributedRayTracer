//
// Created by Daniel on 14/12/2026.
//

#include <gtest/gtest.h>
#include <memory>
#include <optional>
#include <stdexcept>
#include <utility>

#include "rt/hittable_list.hpp"
#include "rt/sphere.hpp"

TEST(HittableListTest, EmptyList) {
    const rt::HittableList world;
    const rt::Ray ray{{0, 0, 0}, {0, 0, -1}};

    EXPECT_FALSE(world.hit(ray, 0.001, 100.0).has_value());
}

TEST(HittableListTest, RejectNullObject) {
    rt::HittableList world;

    EXPECT_THROW(world.add(nullptr), std::invalid_argument);
}

TEST(HittableListTest, AllObjectsMissed) {
    rt::HittableList world;

    world.add(std::make_unique<rt::Sphere>(
        rt::vec3{5, 0, -5}, 1.0));

    world.add(std::make_unique<rt::Sphere>(
        rt::vec3{-5, 0, -5}, 1.0));

    const rt::Ray ray{{0, 0, 0}, {0, 0, -1}};

    EXPECT_FALSE(world.hit(ray, 0.001, 100.0).has_value());
}

TEST(HittableListTest, ClosestHitIndependentOfInsertionOrder) {
    rt::HittableList world1;
    rt::HittableList world2;

    const rt::vec3 nearCenter{0, 0, -3};
    const rt::vec3 farCenter{0, 0, -8};

    world1.add(std::make_unique<rt::Sphere>(farCenter, 1.0));
    world1.add(std::make_unique<rt::Sphere>(nearCenter, 1.0));

    world2.add(std::make_unique<rt::Sphere>(nearCenter, 1.0));
    world2.add(std::make_unique<rt::Sphere>(farCenter, 1.0));

    const rt::Ray ray{{0, 0, 0}, {0, 0, -1}};

    const auto hit1 = world1.hit(ray, 0.001, 100.0);
    const auto hit2 = world2.hit(ray, 0.001, 100.0);

    ASSERT_TRUE(hit1.has_value());
    ASSERT_TRUE(hit2.has_value());

    EXPECT_DOUBLE_EQ(hit1->t, 2.0);
    EXPECT_DOUBLE_EQ(hit2->t, 2.0);
}

TEST(HittableListTest, RespectsIntersectionBounds) {
    rt::HittableList world;

    world.add(std::make_unique<rt::Sphere>(
        rt::vec3{0, 0, -3}, 1.0));

    world.add(std::make_unique<rt::Sphere>(
        rt::vec3{0, 0, -8}, 1.0));

    const rt::Ray ray{{0, 0, 0}, {0, 0, -1}};

    EXPECT_FALSE(world.hit(ray, 0.001, 1.0).has_value());

    const auto hit = world.hit(ray, 5.0, 100.0);

    ASSERT_TRUE(hit.has_value());

    EXPECT_DOUBLE_EQ(hit->t, 7.0);
}

TEST(HittableListTest, Clear) {
    rt::HittableList world;

    world.add(std::make_unique<rt::Sphere>(
        rt::vec3{0, 0, -5}, 1.0));

    const rt::Ray ray{{0, 0, 0}, {0, 0, -1}};

    ASSERT_TRUE(world.hit(ray, 0.001, 100.0).has_value());

    world.clear();

    EXPECT_FALSE(world.hit(ray, 0.001, 100.0).has_value());
}

namespace {

    class TrackedHittable final : public rt::Hittable {
    private:
        int& destructionCount;

    public:
        explicit TrackedHittable(int& count)
            : destructionCount(count) {}

        ~TrackedHittable() override {
            ++destructionCount;
        }

        [[nodiscard]] std::optional<rt::HitRecord> hit(
            const rt::Ray&,
            double,
            double
        ) const noexcept override {
            return std::nullopt;
        }
    };

}

TEST(HittableListTest, ObjectOwnership) {
    int destructionCount = 0;

    {
        rt::HittableList world;

        auto object = std::make_unique<TrackedHittable>(
            destructionCount);

        world.add(std::move(object));

        EXPECT_EQ(object, nullptr);
        EXPECT_EQ(destructionCount, 0);

        world.clear();

        EXPECT_EQ(destructionCount, 1);

        world.add(std::make_unique<TrackedHittable>(
            destructionCount));

        EXPECT_EQ(destructionCount, 1);
    }

    EXPECT_EQ(destructionCount, 2);
}