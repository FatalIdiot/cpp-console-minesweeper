#pragma once

template <typename T>
struct vec2 {
    T x;
    T y;
    bool operator==(const vec2<T>& other) const {
        return x == other.x && y == other.y;
    }
};