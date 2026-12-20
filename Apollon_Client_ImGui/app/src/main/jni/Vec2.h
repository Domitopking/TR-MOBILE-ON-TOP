#pragma once
#include <cmath>

// Vectores simples del port de TR Aura X (traurax_gatyo.h). El cliente real
// usa vec2_t/vec3_t de Minecraft y los helpers Gax*; estos templates existen
// solo para la matematica interna de los motores de rotacion.

template <typename T>
struct Vec2 {
    T x, y;
    Vec2() : x(0), y(0) {}
    Vec2(T x, T y) : x(x), y(y) {}
};

template <typename T>
struct Vec3 {
    T x, y, z;
    Vec3() : x(0), y(0), z(0) {}
    Vec3(T x, T y, T z) : x(x), y(y), z(z) {}

    Vec3 add(const Vec3& o) const { return Vec3(x + o.x, y + o.y, z + o.z); }
    Vec3 sub(const Vec3& o) const { return Vec3(x - o.x, y - o.y, z - o.z); }
    Vec3 mul(T s) const { return Vec3(x * s, y * s, z * s); }

    T magnitude() const { return (T)std::sqrt((double)x * x + (double)y * y + (double)z * z); }

    Vec3 normalize() const {
        T len = magnitude();
        if (len > (T)0) return Vec3(x / len, y / len, z / len);
        return Vec3(0, 0, 0);
    }

    // Angulos (pitch, yaw) en grados desde *this hasta point.
    Vec2<float> CalcAngle(const Vec3& point) const {
        Vec3 d = point.sub(*this);
        float dist = (float)d.magnitude();
        if (dist <= 0.0001f) return Vec2<float>(0.f, 0.f);
        float pitch = -std::asin((float)((double)d.y / dist)) * 57.295776f;
        float yaw = -std::atan2((float)d.x, (float)d.z) * 57.295776f;
        return Vec2<float>(pitch, yaw);
    }
};

template <typename T>
Vec2<T> operator+(const Vec2<T>& a, const Vec2<T>& b) { return Vec2<T>(a.x + b.x, a.y + b.y); }
template <typename T>
Vec2<T> operator-(const Vec2<T>& a, const Vec2<T>& b) { return Vec2<T>(a.x - b.x, a.y - b.y); }

template <typename T>
Vec3<T> operator+(const Vec3<T>& a, const Vec3<T>& b) { return Vec3<T>(a.x + b.x, a.y + b.y, a.z + b.z); }
template <typename T>
Vec3<T> operator-(const Vec3<T>& a, const Vec3<T>& b) { return Vec3<T>(a.x - b.x, a.y - b.y, a.z - b.z); }
template <typename T>
Vec3<T> operator*(const Vec3<T>& a, T b) { return Vec3<T>(a.x * b, a.y * b, a.z * b); }
