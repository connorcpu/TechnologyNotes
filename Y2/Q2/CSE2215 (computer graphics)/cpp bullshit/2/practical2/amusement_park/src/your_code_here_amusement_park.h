#pragma once
// Suppress warnings in third-party code.
#include <framework/disable_all_warnings.h>
DISABLE_WARNINGS_PUSH()
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
DISABLE_WARNINGS_POP()
#include <array>
#include <span>
#include <vector>

static glm::mat4 rotationMatrix(float angle, const glm::vec3& axis)
{
    return glm::rotate(glm::identity<glm::mat4>(), angle, axis);
}
static glm::mat4 translationMatrix(const glm::vec3& translation)
{
    return glm::translate(glm::identity<glm::mat4>(), translation);
}

// !!! DO NOT MODIFY !!!
struct TopSpinState {
    float armAngle { 0 };
    float seatsAngle { 0 };
    float harnessAngle { 0 };
};
// !!! DO NOT MODIFY !!!
struct TopSpinMatrices {
    glm::mat4 supports;
    glm::mat4 arms;
    glm::mat4 seats;
    std::array<glm::mat4, 44> harnesses;
};

// ==========================
// =====    EXERCISE    =====
// ==========================
inline TopSpinMatrices computeTopSpinTransformations(const TopSpinState& topSpinState)
{
    static constexpr int seatsPerRow = 22;
    const float armAngleInRadians = glm::radians(topSpinState.armAngle);
    const float seatsAngleInRadians = glm::radians(topSpinState.seatsAngle);
    const float harnessAngleInRadians = glm::radians(topSpinState.harnessAngle);

    TopSpinMatrices matrices;
    // Place the supports at the origin.
    matrices.supports = glm::identity<glm::mat4>(); // DO NOT CHANGE THIS LINE
    matrices.arms = translationMatrix(glm::vec3(0, 11, 0)) * rotationMatrix(armAngleInRadians, glm::vec3(1, 0, 0));
    matrices.seats = matrices.arms * translationMatrix(glm::vec3(0, -7.8, 0)) * rotationMatrix(seatsAngleInRadians, glm::vec3(1,0,0)) * translationMatrix(glm::vec3(0, -3, 0));
    for (int i = 0; i < seatsPerRow; i++) {
        matrices.harnesses[i*2] = matrices.seats * translationMatrix(glm::vec3((i*(16.0f/22.0f)) - 8, 1.5, 0.95)) * rotationMatrix(harnessAngleInRadians, glm::vec3(1,0,0));
        matrices.harnesses[(i*2)+1] = matrices.seats * translationMatrix(glm::vec3((i*(16.0f/22.0f)) - 8, 1.5, -0.35)) * rotationMatrix(harnessAngleInRadians, glm::vec3(1,0,0));
    }
    return matrices;
}
