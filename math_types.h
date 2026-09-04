#ifndef MATH_TYPES_H
#define MATH_TYPES_H

typedef struct {
	float x, y;
} vec2;

typedef struct {
	float x, y, z;
} vec3;

typedef struct {
	float x, y, z, w;
} vec4;

typedef struct {
	float elements[9];
} mat3;

typedef struct {
	float elements[16];
} mat4;

typedef vec4 quat;

#endif /* MATH_TYPES_H */
