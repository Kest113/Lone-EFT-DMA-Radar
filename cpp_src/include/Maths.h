#pragma once
#include <cmath>

struct Vector2 {
    float x, y;

    Vector2 operator+(const Vector2& other) const { return {x + other.x, y + other.y}; }
    Vector2 operator-(const Vector2& other) const { return {x - other.x, y - other.y}; }
    Vector2 operator*(float scalar) const { return {x * scalar, y * scalar}; }
};

struct Vector3 {
    float x, y, z;

    Vector3 operator+(const Vector3& other) const { return {x + other.x, y + other.y, z + other.z}; }
    Vector3 operator-(const Vector3& other) const { return {x - other.x, y - other.y, z - other.z}; }
    Vector3 operator*(float scalar) const { return {x * scalar, y * scalar, z * scalar}; }

    float Dot(const Vector3& other) const { return x * other.x + y * other.y + z * other.z; }
    float Length() const { return std::sqrt(x * x + y * y + z * z); }
};

struct Matrix4x4 {
    float m[4][4];

    // Basic matrix multiplication or transformation methods would go here
    // For W2S (World to Screen), we usually need a Transpose or specific view matrix layout
};
