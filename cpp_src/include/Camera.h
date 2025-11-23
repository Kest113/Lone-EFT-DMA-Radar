#pragma once
#include "Maths.h"

class Camera {
public:
    Vector3 position;
    Matrix4x4 viewMatrix;

    static Vector3 WorldToScreen(const Vector3& worldPos, const Matrix4x4& viewMatrix, const Vector2& screenSize) {
        // Standard W2S logic
        // Unity uses column-major usually, but check SDK

        // Transpose if needed, assuming row-major storage in struct for now
        // viewMatrix is usually View * Projection

        float x = viewMatrix.m[0][0] * worldPos.x + viewMatrix.m[1][0] * worldPos.y + viewMatrix.m[2][0] * worldPos.z + viewMatrix.m[3][0];
        float y = viewMatrix.m[0][1] * worldPos.x + viewMatrix.m[1][1] * worldPos.y + viewMatrix.m[2][1] * worldPos.z + viewMatrix.m[3][1];
        float w = viewMatrix.m[0][2] * worldPos.x + viewMatrix.m[1][2] * worldPos.y + viewMatrix.m[2][2] * worldPos.z + viewMatrix.m[3][2];

        if (w < 0.01f) return { -1, -1, 0 }; // Behind camera

        Vector3 out;
        out.x = (screenSize.x / 2.0f) * (1.0f + x / w);
        out.y = (screenSize.y / 2.0f) * (1.0f - y / w); // Invert Y
        out.z = w;

        return out;
    }
};
