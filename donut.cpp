#include <iostream>
#include <vector>
#include <cmath>
#include <thread>
#include <chrono>

int main() {
    float A = 0.0f, B = 0.0f;
    const int width = 80;
    const int height = 22;
    const int bufferSize = width * height;

    std::vector<float> zBuffer(bufferSize);
    std::vector<char> output(bufferSize);

    // Illumination characters ordered from dimmest to brightest
    const char* luminanceChars = ".,-~:;=!*#$@";

    // Clear terminal and hide cursor
    std::cout << "\x1b[2J\x1b[?25l";

    while (true) {
        std::fill(output.begin(), output.end(), ' ');
        std::fill(zBuffer.begin(), zBuffer.end(), 0.0f);

        float cosA = std::cos(A), sinA = std::sin(A);
        float cosB = std::cos(B), sinB = std::sin(B);

        // theta goes around the cross-sectional circle of the torus
        for (float theta = 0.0f; theta < 6.28318f; theta += 0.07f) {
            float cosTheta = std::cos(theta), sinTheta = std::sin(theta);

            // phi goes around the center of revolution of the torus
            for (float phi = 0.0f; phi < 6.28318f; phi += 0.02f) {
                float cosPhi = std::cos(phi), sinPhi = std::sin(phi);

                // Circle coordinates before 3D rotation (R1 = 1, R2 = 2)
                float circleX = 2.0f + cosTheta;
                float circleY = sinTheta;

                // 3D coordinates after rotation around X (angle A) and Z (angle B)
                float x = circleX * (cosB * cosPhi + sinA * sinB * sinPhi) - circleY * cosA * sinB;
                float y = circleX * (sinB * cosPhi - sinA * cosB * sinPhi) + circleY * cosA * cosB;
                float z = 5.0f + cosA * circleX * sinPhi + circleY * sinA; // K2 = 5 (viewer distance)
                float ooz = 1.0f / z; // "One over z" for depth buffering

                // 2D screen projection (K1 = 30 for X, 15 for Y to account for terminal character aspect ratio)
                int xp = static_cast<int>(width / 2.0f + 30.0f * ooz * x);
                int yp = static_cast<int>(height / 2.0f - 15.0f * ooz * y);

                // Calculate surface normal dot product with light direction (0, 1, -1)
                float L = cosPhi * cosTheta * sinB - cosA * cosTheta * sinPhi -
                          sinA * sinTheta + cosB * (cosA * sinTheta - cosTheta * sinA * sinPhi);

                // Plot only if the point is within screen bounds and closer than what's already drawn
                if (xp >= 0 && xp < width && yp >= 0 && yp < height) {
                    int idx = xp + width * yp;
                    if (ooz > zBuffer[idx]) {
                        zBuffer[idx] = ooz;
                        int luminanceIndex = static_cast<int>(L * 8.0f);
                        output[idx] = luminanceChars[luminanceIndex > 0 ? luminanceIndex : 0];
                    }
                }
            }
        }

        // Move cursor back to top-left and print the frame
        std::cout << "\x1b[H";
        for (int k = 0; k < bufferSize; ++k) {
            std::cout << (k % width ? output[k] : '\n');
        }
        std::cout.flush();

        // Increment rotation angles
        A += 0.04f;
        B += 0.02f;

        // Control frame rate (~30 FPS)
        std::this_thread::sleep_for(std::chrono::milliseconds(30));
    }

    return 0;
}
//g++ -O3 donut.cpp -o donut