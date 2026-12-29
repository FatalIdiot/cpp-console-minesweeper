#pragma once

template <typename T>
struct vec2 {
    T x;
    T y;
    bool operator==(const vec2<T>& other) const {
        return x == other.x && y == other.y;
    }
    vec2<T>& operator-=(const vec2<T>& other) {
        x -= other.x;
        y -= other.y;
        return *this;
    }
    vec2<T>& operator+=(const vec2<T>& other) {
        x += other.x;
        y += other.y;
        return *this;
    }
    vec2<T> operator*(T v) const {
        return { x * v, y * v };
    }
};