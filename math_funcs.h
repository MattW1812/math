#ifndef MATH_FUNCS_H
#define MATH_FUNCS_H

#include "math/math_types.h"

#include <math.h>

#define MATH_PI 3.14159265358979323846f
#define MATH_HALF_PI (MATH_PI / 2.0f)

static inline bool float_compare(const float a, const float b,
				 const float tolerance)
{
	return fabsf(a - b) < tolerance;
}

/* Angle Unit Conversions */

static inline float deg_to_rad(const float degrees)
{
	return degrees * (MATH_PI / 180.0f);
}

static inline float rad_to_deg(const float radians)
{
	return radians * (180.0f / MATH_PI);
}

/* Vectors */

/* Two Component Vectors */

static inline vec2 vec2_create(const float x, const float y)
{
	return (vec2){x, y};
}

static inline vec2 vec2_zero(void)
{
	return vec2_create(0.0f, 0.0f);
}

static inline vec2 vec2_one(void)
{
	return vec2_create(1.0f, 1.0f);
}

static inline vec2 vec2_right(void)
{
	return vec2_create(1.0f, 0.0f);
}

static inline vec2 vec2_left(void)
{
	return vec2_create(-1.0f, 0.0f);
}

static inline vec2 vec2_up(void)
{
	return vec2_create(0.0f, 1.0f);
}

static inline vec2 vec2_down(void)
{
	return vec2_create(0.0f, -1.0f);
}

static inline vec2 vec2_add(const vec2 a, const vec2 b)
{
	return vec2_create(a.x + b.x, a.y + b.y);
}

static inline vec2 vec2_add_scalar(const vec2 v, const float s)
{
	return vec2_create(v.x + s, v.y + s);
}

static inline vec2 vec2_sub(const vec2 a, const vec2 b)
{
	return vec2_create(a.x - b.x, a.y - b.y);
}

static inline vec2 vec2_sub_scalar(const vec2 v, const float s)
{
	return vec2_create(v.x - s, v.y - s);
}

static inline vec2 vec2_mul(const vec2 a, const vec2 b)
{
	return vec2_create(a.x * b.x, a.y * b.y);
}

static inline vec2 vec2_mul_scalar(const vec2 v, const float s)
{
	return vec2_create(v.x * s, v.y * s);
}

static inline vec2 vec2_div(const vec2 a, const vec2 b)
{
	return vec2_create(a.x / b.x, a.y / b.y);
}

static inline vec2 vec2_div_scalar(const vec2 v, const float s)
{
	const float inv_s = 1.0f / s;
	return vec2_create(v.x * inv_s, v.y * inv_s);
}

static inline float vec2_length_squared(const vec2 v)
{
	return v.x * v.x + v.y * v.y;
}

static inline float vec2_length(const vec2 v)
{
	return sqrtf(vec2_length_squared(v));
}

static inline void vec2_normalise(vec2 *v)
{
	const float length_squared = vec2_length_squared(*v);
	if (length_squared > FLT_EPSILON) {
		const float inv_length = 1.0f / sqrtf(length_squared);
		v->x *= inv_length;
		v->y *= inv_length;
	} else {
		*v = vec2_zero();
	}
}

static inline vec2 vec2_normalised(vec2 v)
{
	vec2_normalise(&v);
	return v;
}

static inline bool vec2_compare(const vec2 a, const vec2 b,
				const float tolerance)
{
	return float_compare(a.x, b.x, tolerance) &&
	       float_compare(a.y, b.y, tolerance);
}

static inline float vec2_dot(const vec2 a, const vec2 b)
{
	return a.x * b.x + a.y * b.y;
}

static inline float vec2_distance_squared(const vec2 a, const vec2 b)
{
	const float dx = a.x - b.x;
	const float dy = a.y - b.y;
	return dx * dx + dy * dy;
}

static inline float vec2_distance(const vec2 a, const vec2 b)
{
	return sqrtf(vec2_distance_squared(a, b));
}

static inline vec2 vec2_lerp(const vec2 a, const vec2 b, const float t)
{
	return vec2_create(a.x + t * (b.x - a.x), a.y + t * (b.y - a.y));
}

static inline vec2 vec2_min(const vec2 a, const vec2 b)
{
	return vec2_create(fminf(a.x, b.x), fminf(a.y, b.y));
}

static inline vec2 vec2_max(const vec2 a, const vec2 b)
{
	return vec2_create(fmaxf(a.x, b.x), fmaxf(a.y, b.y));
}

static inline vec2 vec2_clamp(const vec2 v, const vec2 min_val,
			      const vec2 max_val)
{
	return vec2_max(min_val, vec2_min(max_val, v));
}

static inline vec2 vec2_reflect(const vec2 incident, const vec2 normal)
{
	const float d = vec2_dot(incident, normal);
	return vec2_sub(incident, vec2_mul_scalar(normal, 2.0f * d));
}

static inline vec2 vec2_refract(const vec2 incident, const vec2 normal,
				const float eta)
{
	const float n_dot_i = vec2_dot(normal, incident);
	const float k = 1.0f - eta * eta * (1.0f - n_dot_i * n_dot_i);

	if (k < 0.0f) {
		return vec2_zero();
	}

	const vec2 a = vec2_mul_scalar(incident, eta);
	const vec2 b = vec2_mul_scalar(normal, eta * n_dot_i + sqrtf(k));
	return vec2_sub(a, b);
}

/* Three Component Vectors */

static inline vec3 vec3_create(const float x, const float y, const float z)
{
	return (vec3){x, y, z};
}

static inline vec3 vec3_zero(void)
{
	return vec3_create(0.0f, 0.0f, 0.0f);
}

static inline vec3 vec3_one(void)
{
	return vec3_create(1.0f, 1.0f, 1.0f);
}

static inline vec3 vec3_right(void)
{
	return vec3_create(1.0f, 0.0f, 0.0f);
}

static inline vec3 vec3_left(void)
{
	return vec3_create(-1.0f, 0.0f, 0.0f);
}

static inline vec3 vec3_up(void)
{
	return vec3_create(0.0f, 1.0f, 0.0f);
}

static inline vec3 vec3_down(void)
{
	return vec3_create(0.0f, -1.0f, 0.0f);
}

static inline vec3 vec3_backward(void)
{
	return vec3_create(0.0f, 0.0f, 1.0f);
}

static inline vec3 vec3_forward(void)
{
	return vec3_create(0.0f, 0.0f, -1.0f);
}

static inline vec3 vec3_add(const vec3 a, const vec3 b)
{
	return vec3_create(a.x + b.x, a.y + b.y, a.z + b.z);
}

static inline vec3 vec3_add_scalar(const vec3 v, const float s)
{
	return vec3_create(v.x + s, v.y + s, v.z + s);
}

static inline vec3 vec3_sub(const vec3 a, const vec3 b)
{
	return vec3_create(a.x - b.x, a.y - b.y, a.z - b.z);
}

static inline vec3 vec3_sub_scalar(const vec3 v, const float s)
{
	return vec3_create(v.x - s, v.y - s, v.z - s);
}

static inline vec3 vec3_mul(const vec3 a, const vec3 b)
{
	return vec3_create(a.x * b.x, a.y * b.y, a.z * b.z);
}

static inline vec3 vec3_mul_scalar(const vec3 v, const float s)
{
	return vec3_create(v.x * s, v.y * s, v.z * s);
}

static inline vec3 vec3_div(const vec3 a, const vec3 b)
{
	return vec3_create(a.x / b.x, a.y / b.y, a.z / b.z);
}

static inline vec3 vec3_div_scalar(const vec3 v, const float s)
{
	const float inv_s = 1.0f / s;
	return vec3_create(v.x * inv_s, v.y * inv_s, v.z * inv_s);
}

static inline float vec3_length_squared(const vec3 v)
{
	return v.x * v.x + v.y * v.y + v.z * v.z;
}

static inline float vec3_length(const vec3 v)
{
	return sqrtf(vec3_length_squared(v));
}

static inline void vec3_normalise(vec3 *v)
{
	const float length_squared = vec3_length_squared(*v);
	if (length_squared > FLT_EPSILON) {
		const float inv_length = 1.0f / sqrtf(length_squared);
		v->x *= inv_length;
		v->y *= inv_length;
		v->z *= inv_length;
	} else {
		*v = vec3_zero();
	}
}

static inline vec3 vec3_normalised(vec3 v)
{
	vec3_normalise(&v);
	return v;
}

static inline float vec3_dot(const vec3 a, const vec3 b)
{
	return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline vec3 vec3_cross(const vec3 a, const vec3 b)
{
	return vec3_create(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z,
			   a.x * b.y - a.y * b.x);
}

static inline bool vec3_compare(const vec3 a, const vec3 b,
				const float tolerance)
{
	return float_compare(a.x, b.x, tolerance) &&
	       float_compare(a.y, b.y, tolerance) &&
	       float_compare(a.z, b.z, tolerance);
}

static inline vec3 vec3_rotate(const vec3 v, const quat q)
{
	/* === Optimized vector method === */

	/*
      vec3 u = vec3_create(q.x, q.y, q.z);

      vec3 t = vec3_scale(vec3_cross(u, v), 2.0f);

      vec3 w_t = vec3_scale(t, q.w);

      vec3 u_cross_t = vec3_cross(u, t);

      return vec3_add(v, vec3_add(w_t, u_cross_t));
      */

	/* === Condensed version === */

	vec3 u = vec3_create(q.x, q.y, q.z);

	vec3 t = vec3_mul_scalar(vec3_cross(u, v), 2.0f);

	return vec3_add(v, vec3_add(vec3_mul_scalar(t, q.w), vec3_cross(u, t)));
}

static inline vec3 vec3_reflect(const vec3 incident, const vec3 normal)
{
	const float d = vec3_dot(incident, normal);
	return vec3_sub(incident, vec3_mul_scalar(normal, 2.0f * d));
}

static inline vec3 vec3_refract(const vec3 incident, const vec3 normal,
				const float eta)
{
	const float n_dot_i = vec3_dot(normal, incident);
	const float k = 1.0f - eta * eta * (1.0f - n_dot_i * n_dot_i);

	if (k < 0.0f) {
		return vec3_zero(); /* Total internal reflection */
	}

	const vec3 a = vec3_mul_scalar(incident, eta);
	const vec3 b = vec3_mul_scalar(normal, eta * n_dot_i + sqrtf(k));
	return vec3_sub(a, b);
}

static inline float vec3_distance_squared(const vec3 a, const vec3 b)
{
	const float dx = a.x - b.x;
	const float dy = a.y - b.y;
	const float dz = a.z - b.z;
	return dx * dx + dy * dy + dz * dz;
}

static inline float vec3_distance(const vec3 a, const vec3 b)
{
	return sqrtf(vec3_distance_squared(a, b));
}

static inline vec3 vec3_lerp(const vec3 a, const vec3 b, const float t)
{
	return vec3_create(a.x + t * (b.x - a.x), a.y + t * (b.y - a.y),
			   a.z + t * (b.z - a.z));
}

static inline vec3 vec3_min(const vec3 a, const vec3 b)
{
	return vec3_create(fminf(a.x, b.x), fminf(a.y, b.y), fminf(a.z, b.z));
}

static inline vec3 vec3_max(const vec3 a, const vec3 b)
{
	return vec3_create(fmaxf(a.x, b.x), fmaxf(a.y, b.y), fmaxf(a.z, b.z));
}

static inline vec3 vec3_clamp(const vec3 v, const vec3 min_val,
			      const vec3 max_val)
{
	return vec3_max(min_val, vec3_min(max_val, v));
}

/* Four Component Vectors */

static inline vec4 vec4_create(const float x, const float y, const float z,
			       const float w)
{
	return (vec4){x, y, z, w};
}

static inline vec4 vec4_zero(void)
{
	return vec4_create(0.0f, 0.0f, 0.0f, 0.0f);
}

static inline vec4 vec4_one(void)
{
	return vec4_create(1.0f, 1.0f, 1.0f, 1.0f);
}

static inline vec4 vec4_right(void)
{
	return vec4_create(1.0f, 0.0f, 0.0f, 0.0f);
}

static inline vec4 vec4_left(void)
{
	return vec4_create(-1.0f, 0.0f, 0.0f, 0.0f);
}

static inline vec4 vec4_up(void)
{
	return vec4_create(0.0f, 1.0f, 0.0f, 0.0f);
}

static inline vec4 vec4_down(void)
{
	return vec4_create(0.0f, -1.0f, 0.0f, 0.0f);
}

static inline vec4 vec4_add(const vec4 a, const vec4 b)
{
	return vec4_create(a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w);
}

static inline vec4 vec4_add_scalar(const vec4 v, const float s)
{
	return vec4_create(v.x + s, v.y + s, v.z + s, v.w + s);
}

static inline vec4 vec4_sub(const vec4 a, const vec4 b)
{
	return vec4_create(a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w);
}

static inline vec4 vec4_sub_scalar(const vec4 v, const float s)
{
	return vec4_create(v.x - s, v.y - s, v.z - s, v.w - s);
}

static inline vec4 vec4_mul(const vec4 a, const vec4 b)
{
	return vec4_create(a.x * b.x, a.y * b.y, a.z * b.z, a.w * b.w);
}

static inline vec4 vec4_mul_scalar(const vec4 v, const float s)
{
	return vec4_create(v.x * s, v.y * s, v.z * s, v.w * s);
}

static inline vec4 vec4_div(const vec4 a, const vec4 b)
{
	return vec4_create(a.x / b.x, a.y / b.y, a.z / b.z, a.w / b.w);
}

static inline vec4 vec4_div_scalar(const vec4 v, const float s)
{
	const float inv_s = 1.0f / s;
	return vec4_create(v.x * inv_s, v.y * inv_s, v.z * inv_s, v.w * inv_s);
}

static inline float vec4_length_squared(const vec4 v)
{
	return v.x * v.x + v.y * v.y + v.z * v.z + v.w * v.w;
}

static inline float vec4_length(const vec4 v)
{
	return sqrtf(vec4_length_squared(v));
}

static inline void vec4_normalise(vec4 *v)
{
	const float length_squared = vec4_length_squared(*v);
	if (length_squared > FLT_EPSILON) {
		const float inv_length = 1.0f / sqrtf(length_squared);
		v->x *= inv_length;
		v->y *= inv_length;
		v->z *= inv_length;
		v->w *= inv_length;
	} else {
		*v = vec4_zero();
	}
}

static inline vec4 vec4_normalised(vec4 v)
{
	vec4_normalise(&v);
	return v;
}

static inline bool vec4_compare(const vec4 a, const vec4 b,
				const float tolerance)
{
	return float_compare(a.x, b.x, tolerance) &&
	       float_compare(a.y, b.y, tolerance) &&
	       float_compare(a.z, b.z, tolerance) &&
	       float_compare(a.w, b.w, tolerance);
}

static inline float vec4_dot(const vec4 a, const vec4 b)
{
	return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

static inline float vec4_distance_squared(const vec4 a, const vec4 b)
{
	const float dx = a.x - b.x;
	const float dy = a.y - b.y;
	const float dz = a.z - b.z;
	const float dw = a.w - b.w;
	return dx * dx + dy * dy + dz * dz + dw * dw;
}

static inline float vec4_distance(const vec4 a, const vec4 b)
{
	return sqrtf(vec4_distance_squared(a, b));
}

static inline vec4 vec4_lerp(const vec4 a, const vec4 b, const float t)
{
	return vec4_create(a.x + t * (b.x - a.x), a.y + t * (b.y - a.y),
			   a.z + t * (b.z - a.z), a.w + t * (b.w - a.w));
}

static inline vec4 vec4_min(const vec4 a, const vec4 b)
{
	return vec4_create(fminf(a.x, b.x), fminf(a.y, b.y), fminf(a.z, b.z),
			   fminf(a.w, b.w));
}

static inline vec4 vec4_max(const vec4 a, const vec4 b)
{
	return vec4_create(fmaxf(a.x, b.x), fmaxf(a.y, b.y), fmaxf(a.z, b.z),
			   fmaxf(a.w, b.w));
}

static inline vec4 vec4_clamp(const vec4 v, const vec4 min_val,
			      const vec4 max_val)
{
	return vec4_max(min_val, vec4_min(max_val, v));
}

/* Matrices */

/* 3x3 Matrices */

/*
column-major
0,3,6
1,4,7
2,5,8
*/

static inline mat3 mat3_identity(void)
{
	mat3 m = {0.0f};

	m.elements[0] = 1.0f;
	m.elements[4] = 1.0f;
	m.elements[8] = 1.0f;

	return m;
}

static inline mat3 mat3_from_mat4(const mat4 in)
{
	mat3 out = {0.0f};

	out.elements[0] = in.elements[0];
	out.elements[1] = in.elements[1];
	out.elements[2] = in.elements[2];

	out.elements[3] = in.elements[4];
	out.elements[4] = in.elements[5];
	out.elements[5] = in.elements[6];

	out.elements[6] = in.elements[8];
	out.elements[7] = in.elements[9];
	out.elements[8] = in.elements[10];

	return out;
}

static inline mat3 mat3_mul(const mat3 a, const mat3 b)
{
	mat3 m = {0.0f};
	const float *x = a.elements;
	const float *y = b.elements;
	float *z = m.elements;

	/* Column 0 */
	z[0] = x[0] * y[0] + x[3] * y[1] + x[6] * y[2];
	z[1] = x[1] * y[0] + x[4] * y[1] + x[7] * y[2];
	z[2] = x[2] * y[0] + x[5] * y[1] + x[8] * y[2];

	/* Column 1 */
	z[3] = x[0] * y[3] + x[3] * y[4] + x[6] * y[5];
	z[4] = x[1] * y[3] + x[4] * y[4] + x[7] * y[5];
	z[5] = x[2] * y[3] + x[5] * y[4] + x[8] * y[5];

	/* Column 2 */
	z[6] = x[0] * y[6] + x[3] * y[7] + x[6] * y[8];
	z[7] = x[1] * y[6] + x[4] * y[7] + x[7] * y[8];
	z[8] = x[2] * y[6] + x[5] * y[7] + x[8] * y[8];

	return m;
}

static inline vec3 mat3_mul_vec3(const mat3 m, const vec3 v)
{
	return (vec3){
		m.elements[0] * v.x + m.elements[3] * v.y + m.elements[6] * v.z,
		m.elements[1] * v.x + m.elements[4] * v.y + m.elements[7] * v.z,
		m.elements[2] * v.x + m.elements[5] * v.y +
			m.elements[8] * v.z};
}

/* Matrix Operations */

static inline void mat3_transpose(mat3 *m)
{
	float temp = 0.0f;

	/* Swap (0,1) with (1,0) */
	temp = m->elements[1];
	m->elements[1] = m->elements[3];
	m->elements[3] = temp;

	/* Swap (0,2) with (2,0) */
	temp = m->elements[2];
	m->elements[2] = m->elements[6];
	m->elements[6] = temp;

	/* Swap (1,2) with (2,1) */
	temp = m->elements[5];
	m->elements[5] = m->elements[7];
	m->elements[7] = temp;
}

static inline mat3 mat3_transposed(mat3 m)
{
	mat3_transpose(&m);
	return m;
}

static inline bool mat3_inverse(mat3 *m)
{
	const float *x = m->elements;
	mat3 temp;
	float *z = temp.elements;

	z[0] = x[4] * x[8] - x[5] * x[7];
	z[1] = x[2] * x[7] - x[1] * x[8];
	z[2] = x[1] * x[5] - x[2] * x[4];
	z[3] = x[5] * x[6] - x[3] * x[8];
	z[4] = x[0] * x[8] - x[2] * x[6];
	z[5] = x[2] * x[3] - x[0] * x[5];
	z[6] = x[3] * x[7] - x[4] * x[6];
	z[7] = x[1] * x[6] - x[0] * x[7];
	z[8] = x[0] * x[4] - x[1] * x[3];

	const float det = x[0] * z[0] + x[3] * z[3] + x[6] * z[6];

	if (fabsf(det) <= FLT_EPSILON) {
		return false;
	}

	const float inv_det = 1.0f / det;
	for (uint32_t i = 0; i < 9; i++) {
		z[i] *= inv_det;
	}

	*m = temp;
	return true;
}

static inline mat3 mat3_inverted(mat3 m)
{
	return mat3_inverse(&m) ? m : mat3_identity();
}

/* Rotation Matrices */

static inline mat3 mat3_rotation_x(const float angle_radians)
{
	mat3 m = {0.0f};

	const float cos_theta = cosf(angle_radians);
	const float sin_theta = sinf(angle_radians);

	m.elements[0] = 1.0f;
	m.elements[4] = cos_theta;
	m.elements[5] = sin_theta;
	m.elements[7] = -sin_theta;
	m.elements[8] = cos_theta;

	return m;
}

static inline void mat3_rotate_x(mat3 *m, const float angle_radians)
{
	const float c = cosf(angle_radians);
	const float s = sinf(angle_radians);

	for (int i = 0; i < 3; ++i) {
		const float col1 = m->elements[3 + i];
		const float col2 = m->elements[6 + i];

		m->elements[3 + i] = col1 * c + col2 * s;
		m->elements[6 + i] = col1 * -s + col2 * c;
	}
}

static inline mat3 mat3_rotation_y(const float angle_radians)
{
	mat3 m = {0.0f};

	const float cos_theta = cosf(angle_radians);
	const float sin_theta = sinf(angle_radians);

	m.elements[0] = cos_theta;
	m.elements[2] = -sin_theta;
	m.elements[4] = 1.0f;
	m.elements[6] = sin_theta;
	m.elements[8] = cos_theta;

	return m;
}

static inline void mat3_rotate_y(mat3 *m, const float angle_radians)
{
	const float c = cosf(angle_radians);
	const float s = sinf(angle_radians);

	for (int i = 0; i < 3; ++i) {
		const float col0 = m->elements[i];
		const float col2 = m->elements[6 + i];

		m->elements[i] = col0 * c - col2 * s;
		m->elements[6 + i] = col0 * s + col2 * c;
	}
}

static inline mat3 mat3_rotation_z(const float angle_radians)
{
	mat3 m = {0.0f};

	const float cos_theta = cosf(angle_radians);
	const float sin_theta = sinf(angle_radians);

	m.elements[0] = cos_theta;
	m.elements[1] = sin_theta;
	m.elements[3] = -sin_theta;
	m.elements[4] = cos_theta;
	m.elements[8] = 1.0f;

	return m;
}

static inline void mat3_rotate_z(mat3 *m, const float angle_radians)
{
	const float c = cosf(angle_radians);
	const float s = sinf(angle_radians);

	for (int i = 0; i < 3; ++i) {
		const float col0 = m->elements[i];
		const float col1 = m->elements[3 + i];

		m->elements[i] = col0 * c + col1 * s;
		m->elements[3 + i] = col0 * -s + col1 * c;
	}
}

static inline mat3 mat3_rotation(const vec3 rotation)
{
	const float cx = cosf(rotation.x);
	const float sx = sinf(rotation.x);

	const float cy = cosf(rotation.y);
	const float sy = sinf(rotation.y);

	const float cz = cosf(rotation.z);
	const float sz = sinf(rotation.z);

	const float sx_sy = sx * sy;
	const float cx_sy = cx * sy;

	mat3 m = {0.0f};

	m.elements[0] = cy * cz;
	m.elements[1] = cy * sz;
	m.elements[2] = -sy;

	m.elements[3] = sx_sy * cz - cx * sz;
	m.elements[4] = sx_sy * sz + cx * cz;
	m.elements[5] = sx * cy;

	m.elements[6] = cx_sy * cz + sx * sz;
	m.elements[7] = cx_sy * sz - sx * cz;
	m.elements[8] = cx * cy;

	return m;
}

static inline void mat3_rotate(mat3 *m, const vec3 rotation)
{
	mat3_rotate_z(m, rotation.z);
	mat3_rotate_y(m, rotation.y);
	mat3_rotate_x(m, rotation.x);
}

/* Scaling Matrices */

static inline mat3 mat3_scaling(const vec3 scale)
{
	mat3 m = {0.0f};

	m.elements[0] = scale.x;
	m.elements[4] = scale.y;
	m.elements[8] = scale.z;

	return m;
}

static inline void mat3_scale(mat3 *m, const vec3 scale)
{
	m->elements[0] *= scale.x;
	m->elements[1] *= scale.x;
	m->elements[2] *= scale.x;

	m->elements[3] *= scale.y;
	m->elements[4] *= scale.y;
	m->elements[5] *= scale.y;

	m->elements[6] *= scale.z;
	m->elements[7] *= scale.z;
	m->elements[8] *= scale.z;
}

/* 4x4 Matrices */

/*
column-major
0,4, 8,12
1,5, 9,13
2,6,10,14
3,7,11,15
*/

static inline mat4 mat4_identity(void)
{
	mat4 m = {0.0f};

	m.elements[0] = 1.0f;
	m.elements[5] = 1.0f;
	m.elements[10] = 1.0f;
	m.elements[15] = 1.0f;

	return m;
}

static inline mat4 mat4_from_mat3(const mat3 in)
{
	mat4 out = {0.0f};

	out.elements[0] = in.elements[0];
	out.elements[1] = in.elements[1];
	out.elements[2] = in.elements[2];

	out.elements[4] = in.elements[3];
	out.elements[5] = in.elements[4];
	out.elements[6] = in.elements[5];

	out.elements[8] = in.elements[6];
	out.elements[9] = in.elements[7];
	out.elements[10] = in.elements[8];

	return out;
}

static inline mat4 mat4_mul(const mat4 a, const mat4 b)
{
	mat4 m = {0.0f};
	const float *x = a.elements;
	const float *y = b.elements;
	float *z = m.elements;

	// Column 0
	z[0] = x[0] * y[0] + x[4] * y[1] + x[8] * y[2] + x[12] * y[3];
	z[1] = x[1] * y[0] + x[5] * y[1] + x[9] * y[2] + x[13] * y[3];
	z[2] = x[2] * y[0] + x[6] * y[1] + x[10] * y[2] + x[14] * y[3];
	z[3] = x[3] * y[0] + x[7] * y[1] + x[11] * y[2] + x[15] * y[3];

	// Column 1
	z[4] = x[0] * y[4] + x[4] * y[5] + x[8] * y[6] + x[12] * y[7];
	z[5] = x[1] * y[4] + x[5] * y[5] + x[9] * y[6] + x[13] * y[7];
	z[6] = x[2] * y[4] + x[6] * y[5] + x[10] * y[6] + x[14] * y[7];
	z[7] = x[3] * y[4] + x[7] * y[5] + x[11] * y[6] + x[15] * y[7];

	// Column 2
	z[8] = x[0] * y[8] + x[4] * y[9] + x[8] * y[10] + x[12] * y[11];
	z[9] = x[1] * y[8] + x[5] * y[9] + x[9] * y[10] + x[13] * y[11];
	z[10] = x[2] * y[8] + x[6] * y[9] + x[10] * y[10] + x[14] * y[11];
	z[11] = x[3] * y[8] + x[7] * y[9] + x[11] * y[10] + x[15] * y[11];

	// Column 3
	z[12] = x[0] * y[12] + x[4] * y[13] + x[8] * y[14] + x[12] * y[15];
	z[13] = x[1] * y[12] + x[5] * y[13] + x[9] * y[14] + x[13] * y[15];
	z[14] = x[2] * y[12] + x[6] * y[13] + x[10] * y[14] + x[14] * y[15];
	z[15] = x[3] * y[12] + x[7] * y[13] + x[11] * y[14] + x[15] * y[15];

	return m;
}

static inline vec4 mat4_mul_vec4(const mat4 m, const vec4 v)
{
	return (vec4){m.elements[0] * v.x + m.elements[4] * v.y +
			      m.elements[8] * v.z + m.elements[12] * v.w,
		      m.elements[1] * v.x + m.elements[5] * v.y +
			      m.elements[9] * v.z + m.elements[13] * v.w,
		      m.elements[2] * v.x + m.elements[6] * v.y +
			      m.elements[10] * v.z + m.elements[14] * v.w,
		      m.elements[3] * v.x + m.elements[7] * v.y +
			      m.elements[11] * v.z + m.elements[15] * v.w};
}

/* Matrix Operations */

static inline void mat4_transpose(mat4 *m)
{
	float temp = 0.0f;

	/* Swap (0,1) with (1,0) */
	temp = m->elements[1];
	m->elements[1] = m->elements[4];
	m->elements[4] = temp;

	/* Swap (0,2) with (2,0) */
	temp = m->elements[2];
	m->elements[2] = m->elements[8];
	m->elements[8] = temp;

	/* Swap (0,3) with (3,0) */
	temp = m->elements[3];
	m->elements[3] = m->elements[12];
	m->elements[12] = temp;

	/* Swap (1,2) with (2,1) */
	temp = m->elements[6];
	m->elements[6] = m->elements[9];
	m->elements[9] = temp;

	/* Swap (1,3) with (3,1) */
	temp = m->elements[7];
	m->elements[7] = m->elements[13];
	m->elements[13] = temp;

	/* Swap (2,3) with (3,2) */
	temp = m->elements[11];
	m->elements[11] = m->elements[14];
	m->elements[14] = temp;
}

static inline mat4 mat4_transposed(mat4 m)
{
	mat4_transpose(&m);
	return m;
}

static inline bool mat4_inverse(mat4 *m)
{
	const mat4 copy = *m;
	const float *in = copy.elements;
	float *out = m->elements;

	const float c00 = in[0] * in[5] - in[1] * in[4];
	const float c01 = in[0] * in[6] - in[2] * in[4];
	const float c02 = in[0] * in[7] - in[3] * in[4];
	const float c03 = in[1] * in[6] - in[2] * in[5];
	const float c04 = in[1] * in[7] - in[3] * in[5];
	const float c05 = in[2] * in[7] - in[3] * in[6];

	const float c06 = in[8] * in[13] - in[9] * in[12];
	const float c07 = in[8] * in[14] - in[10] * in[12];
	const float c08 = in[8] * in[15] - in[11] * in[12];
	const float c09 = in[9] * in[14] - in[10] * in[13];
	const float c10 = in[9] * in[15] - in[11] * in[13];
	const float c11 = in[10] * in[15] - in[11] * in[14];

	const float det = c00 * c11 - c01 * c10 + c02 * c09 + c03 * c08 -
			  c04 * c07 + c05 * c06;

	if (fabsf(det) <= FLT_EPSILON) {
		return false;
	}

	const float inv_det = 1.0f / det;

	out[0] = (in[5] * c11 - in[6] * c10 + in[7] * c09) * inv_det;
	out[1] = (-in[1] * c11 + in[2] * c10 - in[3] * c09) * inv_det;
	out[2] = (in[13] * c05 - in[14] * c04 + in[15] * c03) * inv_det;
	out[3] = (-in[9] * c05 + in[10] * c04 - in[11] * c03) * inv_det;

	out[4] = (-in[4] * c11 + in[6] * c08 - in[7] * c07) * inv_det;
	out[5] = (in[0] * c11 - in[2] * c08 + in[3] * c07) * inv_det;
	out[6] = (-in[12] * c05 + in[14] * c02 - in[15] * c01) * inv_det;
	out[7] = (in[8] * c05 - in[10] * c02 + in[11] * c01) * inv_det;

	out[8] = (in[4] * c10 - in[5] * c08 + in[7] * c06) * inv_det;
	out[9] = (-in[0] * c10 + in[1] * c08 - in[3] * c06) * inv_det;
	out[10] = (in[12] * c04 - in[13] * c02 + in[15] * c00) * inv_det;
	out[11] = (-in[8] * c04 + in[9] * c02 - in[11] * c00) * inv_det;

	out[12] = (-in[4] * c09 + in[5] * c07 - in[6] * c06) * inv_det;
	out[13] = (in[0] * c09 - in[1] * c07 + in[2] * c06) * inv_det;
	out[14] = (-in[12] * c03 + in[13] * c01 - in[14] * c00) * inv_det;
	out[15] = (in[8] * c03 - in[9] * c01 + in[10] * c00) * inv_det;

	return true;
}

static inline mat4 mat4_inversed(mat4 m)
{
	return mat4_inverse(&m) ? m : mat4_identity();
}

/* Projection Matrices */

static inline mat4 mat4_orthographic(const float left, const float right,
				     const float bottom, const float top,
				     const float near_plane,
				     const float far_plane)
{
	if (fabsf(near_plane - far_plane) <= FLT_EPSILON) {
		return mat4_identity();
	}

	const float rml = 1.0f / (right - left);
	const float tmb = 1.0f / (top - bottom);
	const float fmn = 1.0f / (far_plane - near_plane);

	mat4 m = {0.0f};

	m.elements[0] = 2.0f * rml;
	m.elements[12] = -(right + left) * rml;
	m.elements[15] = 1.0f;

#ifdef GRAPHICS_API_VULKAN
	/* Vulkan - Flipped Y (+Y points down in NDC) */
	m.elements[5] = -2.0f * tmb;
	m.elements[13] = (top + bottom) * tmb;
#else
	m.elements[5] = 2.0f * tmb;
	m.elements[13] = -(top + bottom) * tmb;
#endif

#ifdef GRAPHICS_API_OPENGL
	/* OpenGL - [-1, 1] clip depth */
	m.elements[10] = -2.0f * fmn;
	m.elements[14] = -(far_plane + near_plane) * fmn;
#else
	/* DirectX/Vulkan/Metal - [0, 1] clip depth */
	m.elements[10] = -1.0f * fmn;
	m.elements[14] = -near_plane * fmn;
#endif

	return m;
}

static inline mat4 mat4_perspective(const float fov_radians,
				    const float aspect_ratio,
				    const float near_plane,
				    const float far_plane)
{
	if (fabsf(near_plane - far_plane) <= FLT_EPSILON) {
		return mat4_identity();
	}

	const float focal_length = 1.0f / tanf(fov_radians * 0.5f);
	const float fmn = 1.0f / (far_plane - near_plane);

	mat4 m = {0.0f};

	m.elements[0] = focal_length / aspect_ratio;
	m.elements[11] = -1.0f;

#ifdef GRAPHICS_API_VULKAN
	/* Vulkan - Flipped Y (+Y points down in NDC) */
	m.elements[5] = -focal_length;
#else
	/* OpenGL / DirectX / Metal (+Y points up in NDC) */
	m.elements[5] = focal_length;
#endif

#ifdef GRAPHICS_API_OPENGL
	/* OpenGL - [-1, 1] clip depth */
	m.elements[10] = -(far_plane + near_plane) * fmn;
	m.elements[14] = -(2.0f * far_plane * near_plane) * fmn;
#else
	/* DirectX / Vulkan / Metal - [0, 1] clip depth */
	m.elements[10] = -far_plane * fmn;
	m.elements[14] = -(far_plane * near_plane) * fmn;
#endif

	return m;
}

/* View Matrices */

static inline mat4 mat4_look_at(const vec3 eye, const vec3 target,
				const vec3 up)
{
	const vec3 f = vec3_normalised(vec3_sub(target, eye));

	const vec3 r = vec3_normalised(vec3_cross(f, up));

	const vec3 u = vec3_cross(r, f);

	mat4 m = {0.0f};

	m.elements[0] = r.x;
	m.elements[1] = u.x;
	m.elements[2] = -f.x;

	m.elements[4] = r.y;
	m.elements[5] = u.y;
	m.elements[6] = -f.y;

	m.elements[8] = r.z;
	m.elements[9] = u.z;
	m.elements[10] = -f.z;

	m.elements[12] = -vec3_dot(r, eye);
	m.elements[13] = -vec3_dot(u, eye);
	m.elements[14] = vec3_dot(f, eye);
	m.elements[15] = 1.0f;

	return m;
}

/* Translation Matrices */

static inline mat4 mat4_translation(const vec3 translation)
{
	mat4 m = mat4_identity();

	m.elements[12] = translation.x;
	m.elements[13] = translation.y;
	m.elements[14] = translation.z;

	return m;
}

static inline void mat4_translate(mat4 *m, const vec3 translation)
{
	m->elements[12] += m->elements[0] * translation.x +
			   m->elements[4] * translation.y +
			   m->elements[8] * translation.z;
	m->elements[13] += m->elements[1] * translation.x +
			   m->elements[5] * translation.y +
			   m->elements[9] * translation.z;
	m->elements[14] += m->elements[2] * translation.x +
			   m->elements[6] * translation.y +
			   m->elements[10] * translation.z;
	m->elements[15] += m->elements[3] * translation.x +
			   m->elements[7] * translation.y +
			   m->elements[11] * translation.z;
}

/* Rotation Matrices */

static inline mat4 mat4_rotation_x(const float angle_radians)
{
	mat4 m = {0.0f};

	const float c = cosf(angle_radians);
	const float s = sinf(angle_radians);

	m.elements[0] = 1.0f;
	m.elements[5] = c;
	m.elements[6] = s;
	m.elements[9] = -s;
	m.elements[10] = c;
	m.elements[15] = 1.0f;

	return m;
}

static inline void mat4_rotate_x(mat4 *m, const float angle_radians)
{
	const float c = cosf(angle_radians);
	const float s = sinf(angle_radians);

	for (int i = 0; i < 4; ++i) {
		const float col1 = m->elements[4 + i];
		const float col2 = m->elements[8 + i];

		m->elements[4 + i] = col1 * c + col2 * s;
		m->elements[8 + i] = col1 * -s + col2 * c;
	}
}

static inline mat4 mat4_rotation_y(const float angle_radians)
{
	mat4 m = {0.0f};

	const float c = cosf(angle_radians);
	const float s = sinf(angle_radians);

	m.elements[0] = c;
	m.elements[2] = -s;
	m.elements[5] = 1.0f;
	m.elements[8] = s;
	m.elements[10] = c;
	m.elements[15] = 1.0f;

	return m;
}

static inline void mat4_rotate_y(mat4 *m, const float angle_radians)
{
	float c = cosf(angle_radians);
	float s = sinf(angle_radians);

	for (int i = 0; i < 4; ++i) {
		const float col0 = m->elements[i];
		const float col2 = m->elements[8 + i];

		m->elements[i] = col0 * c - col2 * s;
		m->elements[8 + i] = col0 * s + col2 * c;
	}
}

static inline mat4 mat4_rotation_z(const float angle_radians)
{
	mat4 m = {0.0f};

	const float c = cosf(angle_radians);
	const float s = sinf(angle_radians);

	m.elements[0] = c;
	m.elements[1] = s;
	m.elements[4] = -s;
	m.elements[5] = c;
	m.elements[10] = 1.0f;
	m.elements[15] = 1.0f;

	return m;
}

static inline void mat4_rotate_z(mat4 *m, const float angle_radians)
{
	const float c = cosf(angle_radians);
	const float s = sinf(angle_radians);

	for (int i = 0; i < 4; ++i) {
		const float col0 = m->elements[i];
		const float col1 = m->elements[4 + i];

		m->elements[i] = col0 * c + col1 * s;
		m->elements[4 + i] = col0 * -s + col1 * c;
	}
}

static inline mat4 mat4_rotation(const vec3 rotation)
{
	return mat4_from_mat3(mat3_rotation(rotation));
}

static inline void mat4_rotate(mat4 *m, const vec3 rotation)
{
	mat4_rotate_z(m, rotation.z);
	mat4_rotate_y(m, rotation.y);
	mat4_rotate_x(m, rotation.x);
}

/* Scaling Matrices */

static inline mat4 mat4_scaling(const vec3 scale)
{
	mat4 m = {0.0f};

	m.elements[0] = scale.x;
	m.elements[5] = scale.y;
	m.elements[10] = scale.z;
	m.elements[15] = 1.0f;

	return m;
}

static inline void mat4_scale(mat4 *m, const vec3 scale)
{
	m->elements[0] *= scale.x;
	m->elements[1] *= scale.x;
	m->elements[2] *= scale.x;
	m->elements[3] *= scale.x;

	m->elements[4] *= scale.y;
	m->elements[5] *= scale.y;
	m->elements[6] *= scale.y;
	m->elements[7] *= scale.y;

	m->elements[8] *= scale.z;
	m->elements[9] *= scale.z;
	m->elements[10] *= scale.z;
	m->elements[11] *= scale.z;
}

/* Transformation Matrices */

static inline mat4 mat4_transformation(const vec3 translation,
				       const vec3 rotation, const vec3 scale)
{
	mat4 m = mat4_rotation(rotation);

	m.elements[0] *= scale.x;
	m.elements[1] *= scale.x;
	m.elements[2] *= scale.x;
	m.elements[4] *= scale.y;
	m.elements[5] *= scale.y;
	m.elements[6] *= scale.y;
	m.elements[8] *= scale.z;
	m.elements[9] *= scale.z;
	m.elements[10] *= scale.z;

	m.elements[12] = translation.x;
	m.elements[13] = translation.y;
	m.elements[14] = translation.z;

	m.elements[15] = 1.0f;

	return m;
}

static inline void mat4_transform(mat4 *m, const vec3 translation,
				  const vec3 rotation, const vec3 scale)
{
	mat4_translate(m, translation);
	mat4_rotate(m, rotation);
	mat4_scale(m, scale);
}

/* Quaternions */

static inline quat quat_identity(void)
{
	return (quat){0.0f, 0.0f, 0.0f, 1.0f};
}

static inline quat quat_mul(const quat a, const quat b)
{
	return (quat){a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
		      a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
		      a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w,
		      a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z};
}

static inline float quat_length_squared(const quat q)
{
	return q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w;
}

static inline float quat_length(const quat q)
{
	return sqrtf(quat_length_squared(q));
}

static inline void quat_normalise(quat *q)
{
	const float length_squared = quat_length_squared(*q);
	if (length_squared > FLT_EPSILON) {
		const float inv_length = 1.0f / sqrtf(length_squared);
		q->x *= inv_length;
		q->y *= inv_length;
		q->z *= inv_length;
		q->w *= inv_length;
	} else {
		*q = quat_identity();
	}
}

static inline quat quat_normalised(quat q)
{
	quat_normalise(&q);
	return q;
}

static inline quat quat_conjugate(const quat q)
{
	return (quat){-q.x, -q.y, -q.z, q.w};
}

static inline void quat_inverse(quat *q)
{
	const float norm_squared = quat_length_squared(*q);
	if (norm_squared > FLT_EPSILON) {
		const float inv_norm_squared = 1.0f / norm_squared;
		q->x = -q->x * inv_norm_squared;
		q->y = -q->y * inv_norm_squared;
		q->z = -q->z * inv_norm_squared;
		q->w = q->w * inv_norm_squared;
	} else {
		*q = quat_identity();
	}
}

static inline quat quat_inversed(quat q)
{
	quat_inverse(&q);
	return q;
}

static inline float quat_dot(const quat a, const quat b)
{
	return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

static inline quat quat_lerp(const quat a, const quat b, const float t)
{
	return (quat){a.x + t * (b.x - a.x), a.y + t * (b.y - a.y),
		      a.z + t * (b.z - a.z), a.w + t * (b.w - a.w)};
}

static inline quat quat_nlerp(const quat a, const quat b, const float t)
{
	quat target = b;
	if (quat_dot(a, b) < 0.0f) {
		target = (quat){-b.x, -b.y, -b.z, -b.w};
	}
	return quat_normalised(quat_lerp(a, target, t));
}

static inline quat quat_slerp(const quat a, const quat b, const float t)
{
	quat target = b;
	float cos_theta = quat_dot(a, b);

	/* Shortest path check: flip orientation if angle is obtuse */
	if (cos_theta < 0.0f) {
		target = (quat){-b.x, -b.y, -b.z, -b.w};
		cos_theta = -cos_theta;
	}

	/* Fall back to nlerp when quaternions are nearly parallel to avoid division by zero */
	if (cos_theta > 0.9995f) {
		return quat_nlerp(a, target, t);
	}

	/* Clamp cos_theta to valid range to prevent acos domain errors */
	if (cos_theta > 1.0f)
		cos_theta = 1.0f;
	else if (cos_theta < -1.0f)
		cos_theta = -1.0f;

	const float theta = acosf(cos_theta);
	const float sin_theta = sinf(theta);

	const float scale_a = sinf((1.0f - t) * theta) / sin_theta;
	const float scale_b = sinf(t * theta) / sin_theta;

	return (quat){scale_a * a.x + scale_b * target.x,
		      scale_a * a.y + scale_b * target.y,
		      scale_a * a.z + scale_b * target.z,
		      scale_a * a.w + scale_b * target.w};
}

static inline quat quat_squad(const quat a, const quat b, const quat c,
			      const quat d, const float t)
{
	const quat p0 = quat_slerp(a, b, t);
	const quat p1 = quat_slerp(c, d, t);

	return quat_slerp(p0, p1, 2.0f * t * (1.0f - t));
}

static inline mat3 quat_to_mat3(const quat q)
{
	const float xx = q.x * q.x;
	const float yy = q.y * q.y;
	const float zz = q.z * q.z;
	const float xy = q.x * q.y;
	const float xz = q.x * q.z;
	const float yz = q.y * q.z;
	const float wx = q.w * q.x;
	const float wy = q.w * q.y;
	const float wz = q.w * q.z;

	mat3 m = {0.0f};

	/* Column 0 */
	m.elements[0] = 1.0f - 2.0f * (yy + zz);
	m.elements[1] = 2.0f * (xy + wz);
	m.elements[2] = 2.0f * (xz - wy);

	/* Column 1 */
	m.elements[3] = 2.0f * (xy - wz);
	m.elements[4] = 1.0f - 2.0f * (xx + zz);
	m.elements[5] = 2.0f * (yz + wx);

	/* Column 2 */
	m.elements[6] = 2.0f * (xz + wy);
	m.elements[7] = 2.0f * (yz - wx);
	m.elements[8] = 1.0f - 2.0f * (xx + yy);

	return m;
}

static inline mat4 quat_to_mat4(const quat q)
{
	const float xx = q.x * q.x;
	const float yy = q.y * q.y;
	const float zz = q.z * q.z;
	const float xy = q.x * q.y;
	const float xz = q.x * q.z;
	const float yz = q.y * q.z;
	const float wx = q.w * q.x;
	const float wy = q.w * q.y;
	const float wz = q.w * q.z;

	mat4 m = {0.0f};

	/* Column 0 */
	m.elements[0] = 1.0f - 2.0f * (yy + zz);
	m.elements[1] = 2.0f * (xy + wz);
	m.elements[2] = 2.0f * (xz - wy);
	m.elements[3] = 0.0f;

	/* Column 1 */
	m.elements[4] = 2.0f * (xy - wz);
	m.elements[5] = 1.0f - 2.0f * (xx + zz);
	m.elements[6] = 2.0f * (yz + wx);
	m.elements[7] = 0.0f;

	/* Column 2 */
	m.elements[8] = 2.0f * (xz + wy);
	m.elements[9] = 2.0f * (yz - wx);
	m.elements[10] = 1.0f - 2.0f * (xx + yy);
	m.elements[11] = 0.0f;

	/* Column 3 */
	m.elements[12] = 0.0f;
	m.elements[13] = 0.0f;
	m.elements[14] = 0.0f;
	m.elements[15] = 1.0f;

	return m;
}

static inline quat quat_from_axis_angle(vec3 axis, float angle_radians)
{
	const float half_angle = angle_radians * 0.5f;
	const float s = sinf(half_angle);
	const vec3 norm_axis = vec3_normalised(axis);

	return (quat){norm_axis.x * s, norm_axis.y * s, norm_axis.z * s,
		      cosf(half_angle)};
}

static inline void quat_to_axis_angle(const quat q, vec3 *out_axis,
				      float *out_angle_radians)
{
	quat q_norm = quat_normalised(q);

	/* Clamp w to valid cosine range */
	if (q_norm.w > 1.0f)
		q_norm.w = 1.0f;
	if (q_norm.w < -1.0f)
		q_norm.w = -1.0f;

	*out_angle_radians = 2.0f * acosf(q_norm.w);
	const float s = sqrtf(1.0f - q_norm.w * q_norm.w);

	if (s < FLT_EPSILON) {
		out_axis->x = 1.0f;
		out_axis->y = 0.0f;
		out_axis->z = 0.0f;
	} else {
		out_axis->x = q_norm.x / s;
		out_axis->y = q_norm.y / s;
		out_axis->z = q_norm.z / s;
	}
}

static inline quat quat_from_euler(const vec3 euler_radians)
{
	const float cx = cosf(euler_radians.x * 0.5f);
	const float sx = sinf(euler_radians.x * 0.5f);
	const float cy = cosf(euler_radians.y * 0.5f);
	const float sy = sinf(euler_radians.y * 0.5f);
	const float cz = cosf(euler_radians.z * 0.5f);
	const float sz = sinf(euler_radians.z * 0.5f);

	return (quat){sx * cy * cz - cx * sy * sz, cx * sy * cz + sx * cy * sz,
		      cx * cy * sz - sx * sy * cz, cx * cy * cz + sx * sy * sz};
}

static inline vec3 quat_to_euler(const quat q)
{
	vec3 euler;

	/* Roll (X axis) */
	const float sinr_cosp = 2.0f * (q.w * q.x + q.y * q.z);
	const float cosr_cosp = 1.0f - 2.0f * (q.x * q.x + q.y * q.y);
	euler.x = atan2f(sinr_cosp, cosr_cosp);

	/* Pitch (Y axis) with gimbal lock protection */
	const float sinp = 2.0f * (q.w * q.y - q.z * q.x);
	if (fabsf(sinp) >= 1.0f) {
		euler.y = copysignf(1.57079632679f, sinp);
	} else {
		euler.y = asinf(sinp);
	}

	/* Yaw (Z axis) */
	const float siny_cosp = 2.0f * (q.w * q.z + q.x * q.y);
	const float cosy_cosp = 1.0f - 2.0f * (q.y * q.y + q.z * q.z);
	euler.z = atan2f(siny_cosp, cosy_cosp);

	return euler;
}

#endif /* MATH_FUNCS_H */
