#pragma once
#include <deque>
#include <cmath>
#include <cstdio>
#include <stdexcept>
#include <sensor_msgs/msg/imu.hpp>
#include <sensor_msgs/msg/point_cloud2.hpp>
#include <nav_msgs/msg/odometry.hpp>
#include <nav_msgs/msg/path.hpp>
#include <livox_ros_driver2/msg/custom_msg.hpp>
#include <yaml-cpp/yaml.h>

using Stamp = builtin_interfaces::msg::Time;
inline double seconds_of(const Stamp &t) { return double(t.sec) + 1e-9 * double(t.nanosec); }
inline Stamp from_seconds(double t) {
    Stamp s;
    s.sec = std::floor(t);
    s.nanosec = std::lround((t - s.sec) * 1e9);
    if (s.nanosec == 1000000000) { ++s.sec; s.nanosec = 0; }
    return s;
}
// Read the original nested YAML directly, including integer-valued double parameters.
struct Configuration {
    YAML::Node root;
    template<typename T> void param(std::string key, T &out, T fallback) const {
        const auto slash = key.find('/');
        const auto group = slash == std::string::npos ? root : root[key.substr(0, slash)];
        const auto leaf = key.substr(slash + 1);
        if (!group || !group[leaf]) out = fallback;
        else out = group[leaf].as<T>();
    }
};
