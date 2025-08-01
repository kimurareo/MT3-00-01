#include <Novice.h>
#include <math.h>
#include <cmath>
#include <cstdio>
#include <imgui.h>

const char kWindowTitle[] = "LC1D_10_キムラ_レオ_タイトル";

// 4x4行列の構造体
struct Matrix4x4 {
	float m[4][4];

	static Matrix4x4 Identity() {
		Matrix4x4 mat;
		for (int i = 0; i < 4; ++i) mat.m[i][i] = 1.0f;
		return mat;
	}

};

double M_PI = 3.14159265;

struct Vector3
{
	float x;
	float y;
	float z;
};

struct Sphere {
	Vector3 center;
	float radius;
};

struct Line {
	Vector3 origin;
	Vector3 diff;
};

struct Ray {
	Vector3 origin;
	Vector3 diff;
};

struct Segment {
	Vector3 origin;
	Vector3 diff;
};

//==============================================================
// 関数の作成
//==============================================================
 
// 加算
Vector3 Add(const Vector3& v1, const Vector3& v2) {

	Vector3 result = {};

	result.x = v1.x + v2.x;
	result.y = v1.y + v2.y;
	result.z = v1.z + v2.z;

	return result;
};

// 減算
Vector3 Subtract(const Vector3& v1, const Vector3& v2) {

	Vector3 result = {};

	result.x = v1.x - v2.x;
	result.y = v1.y - v2.y;
	result.z = v1.z - v2.z;

	return result;
};



Matrix4x4 Multiply(const Matrix4x4& m1, const Matrix4x4& m2) {
	Matrix4x4 result = {};
	for (int row = 0; row < 4; row++) {
		for (int col = 0; col < 4; col++) {
			result.m[row][col] =
				m1.m[row][0] * m2.m[0][col] +
				m1.m[row][1] * m2.m[1][col] +
				m1.m[row][2] * m2.m[2][col] +
				m1.m[row][3] * m2.m[3][col];
		}
	}
	return result;
}


Vector3 Transform(const Vector3& v, const Matrix4x4& m) {
	float x = v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0] + m.m[3][0];
	float y = v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1] + m.m[3][1];
	float z = v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2] + m.m[3][2];
	float w = v.x * m.m[0][3] + v.y * m.m[1][3] + v.z * m.m[2][3] + m.m[3][3];

	// 透視除算（wが0でない場合）
	if (w != 0.0f) {
		x /= w;
		y /= w;
		z /= w;
	}

	return { x, y, z };
}

Matrix4x4 MakeViewPortMatrix(float left, float top, float width, float height, float minDepth, float maxDepth) {
	Matrix4x4 result = {};

	// X軸はNDCの[-1,1]をスクリーンの[left, left+width]に変換
	result.m[0][0] = width / 2.0f;
	result.m[3][0] = left + width / 2.0f;

	// Y軸はNDCの[-1,1]をスクリーンの[top, top+height]に変換、Yは反転
	result.m[1][1] = -height / 2.0f;
	result.m[3][1] = top + height / 2.0f;

	// Z軸はNDCの[0,1]を[ minDepth, maxDepth ]に変換
	result.m[2][2] = maxDepth - minDepth;
	result.m[3][2] = minDepth;

	// 同次座標のための設定
	result.m[3][3] = 1.0f;

	return result;
}


// ウィンドウサイズ
const int windowWidth = 1280;
const int windowHeight = 720;



// Sphereを描画
void DrawSphere(const Sphere& sphere, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix, uint32_t color) {

	// 分割数
	const uint32_t kSubdivision = 10;
	// 経度分割1つ分の角度
	const float kLoneEvery = float(M_PI * 2.0f / float(kSubdivision));
	// 緯度分割1つ分の角度
	const float kLatEvery = float(M_PI / float(kSubdivision));

	// 緯度の方向に分割
	for (uint32_t latIndex = 1; latIndex < kSubdivision; ++latIndex) {
		// 現在の緯度
		float lat = -float(M_PI / 2.0f) + kLatEvery * float(latIndex);
		Vector3 frontPoint = {};
		// 経度の方向に分割 0~2π
		for (uint32_t lonIndex = 0; lonIndex <= kSubdivision; ++lonIndex) {
			// 現在の経度
			float lon = lonIndex * kLoneEvery;

			Vector3 spherePoint = {
				sphere.center.x + sphere.radius * std::cosf(lat) * std::cosf(lon), sphere.center.y + sphere.radius * std::sinf(lat), sphere.center.z + sphere.radius * std::cosf(lat) * std::sinf(lon)
			};
			Vector3 screenPoint = Transform(spherePoint, viewProjectionMatrix);
			screenPoint = Transform(screenPoint, viewportMatrix);

			if (lonIndex > 0) {
				Novice::DrawLine(static_cast<int>(frontPoint.x), static_cast<int>(frontPoint.y), static_cast<int>(screenPoint.x), static_cast<int>(screenPoint.y), color);
			}

			frontPoint = screenPoint;
		}
	}


	// 経度の方向に分割
	for (uint32_t lonIndex = 0; lonIndex < kSubdivision; ++lonIndex) {
		// 現在の緯度
		float lon = lonIndex * kLoneEvery;
		Vector3 prevPoint = {};
		// 緯度の方向に分割 0~2π
		for (uint32_t latIndex = 0; latIndex <= kSubdivision; ++latIndex) {
			// 現在の緯度
			float lat = -float(M_PI / 2.0f) + kLatEvery * float(latIndex);

			Vector3 point = {
				sphere.center.x + sphere.radius * std::cosf(lat) * std::cosf(lon), sphere.center.y + sphere.radius * std::sinf(lat), sphere.center.z + sphere.radius * std::cosf(lat) * std::sinf(lon)
			};

			Vector3 screenPoint = Transform(point, viewProjectionMatrix);
			screenPoint = Transform(screenPoint, viewportMatrix);

			if (latIndex > 0) {
				Novice::DrawLine(static_cast<int>(prevPoint.x), static_cast<int>(prevPoint.y), static_cast<int>(screenPoint.x), static_cast<int>(screenPoint.y), color);
			}

			prevPoint = screenPoint;
		}
	}
}

// Gridを描画
void DrawGrid(const Matrix4x4& viewProjectionMatrix, const Matrix4x4& viewportMatrix) {

	// Gridの半分の幅
	const float kGridHalfWidth = 2.0f;
	// 分割数
	const uint32_t kSubdivision = 10;
	// 1つ分の長さ
	const float kGridEvery = (kGridHalfWidth * 2.0f) / float(kSubdivision);
	// 奥から手前に引く
	for (uint32_t xIndex = 0; xIndex <= kSubdivision; ++xIndex) {

		// 上の情報を使いワールド座標系の始点と終点を求める
		float x = -kGridHalfWidth + xIndex * kGridEvery;
		Vector3 start = { x, 0.0f, -kGridHalfWidth };
		Vector3 end = { x, 0.0f, +kGridHalfWidth };

		start = Transform(start, viewProjectionMatrix);
		start = Transform(start, viewportMatrix);

		end = Transform(end, viewProjectionMatrix);
		end = Transform(end, viewportMatrix);

		// 変換した座標を使って表示。色は薄い灰色,原点は黒
		uint32_t color = (fabsf(x) < 0.001f) ? 0x000000FF : 0xAAAAAAFF; // 原点は黒

		Novice::DrawLine(static_cast<int>(start.x), static_cast<int>(start.y), static_cast<int>(end.x), static_cast<int>(end.y), color);
	}

	// 左から右に引く
	for (uint32_t zIndex = 0; zIndex <= kSubdivision; ++zIndex) {
		// 上の情報を使いワールド座標系の始点と終点を求める
		float z = -kGridHalfWidth + zIndex * kGridEvery;
		Vector3 start = { -kGridHalfWidth, 0.0f, z };
		Vector3 end = { +kGridHalfWidth, 0.0f, z };

		start = Transform(start, viewProjectionMatrix);
		start = Transform(start, viewportMatrix);

		end = Transform(end, viewProjectionMatrix);
		end = Transform(end, viewportMatrix);

		uint32_t color = (fabsf(z) < 0.001f) ? 0x000000FF : 0xAAAAAAFF; // 原点は黒

		Novice::DrawLine(static_cast<int>(start.x), static_cast<int>(start.y), static_cast<int>(end.x), static_cast<int>(end.y), color);
	}
}

Vector3 Project(const Vector3& v1, const Vector3& v2) {

	float v2LengthSq = v2.x * v2.x + v2.y * v2.y + v2.z * v2.z;
	if (v2LengthSq == 0.0f) {
		return { 0.0f, 0.0f, 0.0f };  // 零ベクトルに射影しても意味がない
	}

	float dot = v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
	float scale = dot / v2LengthSq;

	return {
		v2.x * scale,
		v2.y * scale,
		v2.z * scale
	};

}

Vector3 ClossetPoint(const Vector3& point, const Segment& segment) {

	Vector3 v = segment.diff;
	Vector3 w = {
		point.x - segment.origin.x,
		point.y - segment.origin.y,
		point.z - segment.origin.z
	};

	float vLengthSq = v.x * v.x + v.y * v.y + v.z * v.z;
	if (vLengthSq == 0.0f) {
		// 線分が長さ0の場合、始点を返す
		return segment.origin;
	}

	float t = (w.x * v.x + w.y * v.y + w.z * v.z) / vLengthSq;

	// tを0〜1にクランプ（線分上の点に制限）
	if (t < 0.0f) t = 0.0f;
	if (t > 1.0f) t = 1.0f;

	return {
		segment.origin.x + v.x * t,
		segment.origin.y + v.y * t,
		segment.origin.z + v.z * t
	};

}


// ビューポート行列を作る（左上原点で高さは反転）
Matrix4x4 viewportMatrix = MakeViewPortMatrix(
	0,               // left
	0,               // top
	(float)windowWidth,   // width
	(float)windowHeight,  // height
	0.0f,            // minDepth
	1.0f             // maxDepth
);


Matrix4x4 MakeAffineMatrix(Vector3 scale, Vector3 rotate, Vector3 translate) {
	Matrix4x4 result = {};

	// 回転（Z→X→Yの順）
	float cosX = cosf(rotate.x), sinX = sinf(rotate.x);
	float cosY = cosf(rotate.y), sinY = sinf(rotate.y);
	float cosZ = cosf(rotate.z), sinZ = sinf(rotate.z);

	Matrix4x4 rotX = {
		1,     0,      0,    0,
		0,  cosX,  sinX,    0,
		0, -sinX,  cosX,    0,
		0,     0,     0,    1
	};

	Matrix4x4 rotY = {
		cosY,  0, -sinY, 0,
		   0,  1,     0, 0,
		sinY,  0,  cosY, 0,
		   0,  0,     0, 1
	};

	Matrix4x4 rotZ = {
		cosZ, sinZ, 0, 0,
	   -sinZ, cosZ, 0, 0,
		   0,    0, 1, 0,
		   0,    0, 0, 1
	};

	Matrix4x4 rotation = Multiply(rotZ, Multiply(rotX, rotY));

	// スケーリング
	Matrix4x4 scaling = {
		scale.x, 0,       0,       0,
		0,       scale.y, 0,       0,
		0,       0,       scale.z, 0,
		0,       0,       0,       1
	};

	// 平行移動
	Matrix4x4 translation = {
		1, 0, 0, 0,
		0, 1, 0, 0,
		0, 0, 1, 0,
		translate.x, translate.y, translate.z, 1
	};

	// 合成
	result = Multiply(scaling, rotation);
	result = Multiply(result, translation);
	return result;
}

//Vector3 Transform(const Vector3& v, const Matrix4x4& m) {
//	float x = v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0] + m.m[3][0];
//	float y = v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1] + m.m[3][1];
//	float z = v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2] + m.m[3][2];
//	float w = v.x * m.m[0][3] + v.y * m.m[1][3] + v.z * m.m[2][3] + m.m[3][3];
//
//	if (w != 0.0f) {
//		x /= w;
//		y /= w;
//		z /= w;
//	}
//
//	return { x, y, z };
//}

Matrix4x4 Inverse(const Matrix4x4& m) {
	Matrix4x4 result = {};

	// 転置（回転部分）
	for (int row = 0; row < 3; ++row) {
		for (int col = 0; col < 3; ++col) {
			result.m[row][col] = m.m[col][row];
		}
	}

	// 平行移動の逆
	result.m[3][0] = -(m.m[3][0] * result.m[0][0] + m.m[3][1] * result.m[1][0] + m.m[3][2] * result.m[2][0]);
	result.m[3][1] = -(m.m[3][0] * result.m[0][1] + m.m[3][1] * result.m[1][1] + m.m[3][2] * result.m[2][1]);
	result.m[3][2] = -(m.m[3][0] * result.m[0][2] + m.m[3][1] * result.m[1][2] + m.m[3][2] * result.m[2][2]);
	result.m[3][3] = 1.0f;

	return result;
}

// 透視投影行列
Matrix4x4 MakePerspectiFovMatrix(float fovY, float aspectRatio, float nearClip, float farClip) {

	Matrix4x4 result = {};

	float f = 1.0f / tanf(fovY * 0.5f);

	result.m[0][0] = f / aspectRatio;
	result.m[1][1] = f;
	result.m[2][2] = farClip / (farClip - nearClip);
	result.m[2][3] = 1.0f;
	result.m[3][2] = (-nearClip * farClip) / (farClip - nearClip);
	result.m[3][3] = 0.0f;

	return result;

}

// 正射影行列
Matrix4x4 MakeOrthographicMatrix(float left, float top, float right, float bottom, float nearClip, float farClip) {

	Matrix4x4 result = {};

	result.m[0][0] = 2.0f / (right - left);
	result.m[1][1] = 2.0f / (top - bottom);
	result.m[2][2] = 1.0f / (farClip - nearClip);
	result.m[3][0] = (left + right) / (left - right);
	result.m[3][1] = (top + bottom) / (bottom - top);
	result.m[3][2] = nearClip / (nearClip - farClip);
	result.m[3][3] = 1.0f;

	return result;
}

// ビューポート変換行列
//Matrix4x4 MakeViewPortMatrix(float left, float top, float width, float height, float minDepth, float maxDepth) {
//
//	Matrix4x4 result = {};
//
//	result.m[0][0] = width / 2.0f;
//	result.m[1][1] = -height / 2.0f;  // Y軸の反転に注意
//	result.m[2][2] = maxDepth - minDepth;
//	result.m[3][0] = left + width / 2.0f;
//	result.m[3][1] = top + height / 2.0f;
//	result.m[3][2] = minDepth;
//	result.m[3][3] = 1.0f;
//
//	return result;
//
//}



static const int kColumWidth = 60;
static const int kRowHeight = 20;


void MatrixScreenPrintf(int x, int y, const Matrix4x4& matrix, const char* label) {

	Novice::ScreenPrintf(x, y, "%s", label);

	for (int row = 0; row < 4; ++row) {

		for (int column = 0; column < 4; ++column) {

			Novice::ScreenPrintf(
				x + column * kColumWidth, (y + row * kRowHeight) + 20, "%6.02f", matrix.m[row][column]
			);

		}

	}

}



// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1280, 720);

	// キー入力結果を受け取る箱
	char keys[256] = {0};
	char preKeys[256] = {0};

	//==============================================================
	// 宣言と初期化
	//==============================================================
	
	Vector3 cameraTranslate{ 0.0f,1.9f,-6.49f };
	Vector3 cameraRotate{ 0.36f,0.0f,0.0f };

	// スケーリングは1（カメラにはスケーリング不要）
	Vector3 scale = { 1.0f, 1.0f, 1.0f };

	// 射影行列
	float fovY = 0.45f;
	float aspect = float(windowWidth) / float(windowHeight);
	float nearClip = 0.1f;
	float farClip = 100.0f;

	Segment segment{ {-2.0f,-1.0f,0.0f},{3.0f,2.0f,2.0f} };
	Vector3 point{ -1.5f,0.6f,0.6f };

	Vector3 project = Project(Subtract(point,segment.origin),segment.diff);

	Vector3 closesPoint = ClossetPoint(point, segment);

	// ウィンドウの×ボタンが押されるまでループ
	while (Novice::ProcessMessage() == 0) {
		// フレームの開始
		Novice::BeginFrame();

		// キー入力を受け取る
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		///
		/// ↓更新処理ここから
		///
		
		// カメラのアフィン行列とビュー行列
		Matrix4x4 cameraMatrix = MakeAffineMatrix(scale, cameraRotate, cameraTranslate);
		Matrix4x4 viewMatrix = Inverse(cameraMatrix);

		// プロジェクション行列
		Matrix4x4 projectionMatrix = MakePerspectiFovMatrix(fovY, aspect, nearClip, farClip);

		// ビュープロジェクション行列
		Matrix4x4 viewProjectionMatrix = Multiply(viewMatrix, projectionMatrix);
		
		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///

		// 計算した数値を関数で表示する
	
		DrawGrid(viewProjectionMatrix, viewportMatrix);               // グリッド描画
		//DrawSphere(sphere, viewProjectionMatrix, viewportMatrix, 0xFFFFFFFF);
		
		Sphere pointSphere{ point,0.01f };
		Sphere closestPointSphere{ closesPoint,0.01f };
		DrawSphere(pointSphere, viewProjectionMatrix, viewportMatrix, RED);
		DrawSphere(closestPointSphere, viewProjectionMatrix, viewportMatrix, BLACK);


		Vector3 start = Transform(Transform(segment.origin, viewProjectionMatrix), viewportMatrix);
		Vector3 end = Transform(Transform(Add(segment.origin, segment.diff), viewProjectionMatrix), viewportMatrix);
		Novice::DrawLine(int(start.x), int(start.y), int(end.x), int(end.y), WHITE);


		ImGui::Begin("Window");
		ImGui::DragFloat3("CameraTranslate", &cameraTranslate.x, 0.01f);
		ImGui::InputFloat3("Project", &project.x,"%.3f", ImGuiInputTextFlags_ReadOnly);
		ImGui::End();


		///
		/// ↑描画処理ここまで
		///

		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}
