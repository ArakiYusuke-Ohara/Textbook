#include "MyMath.h"

VECTOR VecCreate(VECTOR start, VECTOR end)
{
	VECTOR result = { 0 };

	result.x = end.x - start.x;
	result.y = end.y - start.y;
	result.z = end.z - start.z;

	return result; 
}

VECTOR VecAdd(VECTOR vecA, VECTOR vecB)
{
	VECTOR result = { 0 };

	result.x = vecA.x + vecB.x;
	result.y = vecA.y + vecB.y;
	result.z = vecA.z + vecB.z;

	return result;
}

VECTOR VecScale(VECTOR vec, float scale)
{
	VECTOR result = { 0 };

	result.x = vec.x * scale;
	result.y = vec.y * scale;
	result.z = vec.z * scale;

	return result;
}

float VecLong(VECTOR vec)
{
	return sqrtf((vec.x * vec.x) + (vec.y * vec.y) + (vec.z * vec.z));
}

VECTOR VecNormalize(VECTOR vec)
{
	// ベクトルの長さを計算
	float vecLong = VecLong(vec);

	// もしも長さが0だと0割り算が起きるのでここで終了
	if (vecLong == 0.0f)
	{
		return VGet(0.0f, 0.0f, 0.0f);
	}

	// ベクトルを自身の長さで割り算すると正規化できる
	// Longで割るということは 1 / Long で掛け算するのと等しい
	VECTOR result = VecScale(vec, 1.0f / vecLong);

	return result;
}

float VecDot(VECTOR vecA, VECTOR vecB)
{
	return vecA.x * vecB.x + vecA.y * vecB.y + vecA.z * vecB.z;
}

float VecCross2D(VECTOR vecA, VECTOR vecB)
{
	return vecA.x * vecB.y - vecA.y * vecB.x;
}

VECTOR VecCross3D(VECTOR vecA, VECTOR vecB)
{
	VECTOR result = { 0 };

	result.x = vecA.y * vecB.z - vecA.z * vecB.y;
	result.y = vecA.z * vecB.x - vecA.x * vecB.z;
	result.z = vecA.x * vecB.y - vecA.y * vecB.x;

	return result;
}

VECTOR GetDirXY(float angle)
{
	VECTOR result = { 0 };
	result.x = cosf(angle);
	result.y = sinf(angle);

	return result;
}

VECTOR VecTangent(VECTOR vecIncident, VECTOR vecNormal)
{
	// ① 入射ベクトルを反転する
	VECTOR reversIncident = VecScale(vecIncident, -1.0f);

	// ② ①と法線ベクトルの内積を計算する
	float dot = VecDot(reversIncident, vecNormal);

	// ③ 向きは法線ベクトル、長さは②のベクトルを用意する
	VECTOR afterPos = VecScale(vecNormal, dot);

	// ④ 接線ベクトルは 入射ベクトル + ③のベクトル
	return VecAdd(vecIncident, afterPos);
}

VECTOR VecReflact(VECTOR vecIncident, VECTOR vecNormal)
{
	// ① 入射ベクトルを反転する
	VECTOR reversIncident = VecScale(vecIncident, -1.0f);

	// ② ①と法線ベクトルの内積を計算する
	float dot = VecDot(reversIncident, vecNormal);

	// ③ 向きは法線ベクトル、長さは②を2倍にしたベクトルを用意する
	VECTOR afterPos = VecScale(vecNormal, dot * 2.0f);

	// ④ 反射ベクトルは 入射ベクトル + ③のベクトル
	return VecAdd(vecIncident, afterPos);
}

/// <summary>
/// 線形補完関数
/// a～bの間でtの時の値を返却する
/// 例：a = 0 b = 100 t = 0.5 のとき 結果は50
/// </summary>
/// <param name="a">最小値</param>
/// <param name="b">最大値</param>
/// <param name="t">0.0～1.0の値</param>
/// <returns></returns>
float Lerp(float a, float b, float t)
{
	return a + (b - a) * t;
}
