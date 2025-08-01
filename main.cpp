#include <Novice.h>
#include <math.h>
#include <cmath>
#include <cstdio>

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

//==============================================================
// 関数の作成
//==============================================================
 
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

// ビューポート行列を作る（左上原点で高さは反転）
Matrix4x4 viewportMatrix = MakeViewPortMatrix(
	0,               // left
	0,               // top
	(float)windowWidth,   // width
	(float)windowHeight,  // height
	0.0f,            // minDepth
	1.0f             // maxDepth
);


void DrawSphere(const Sphere& sphere, const Matrix4x4& viewProjectionMatrix, const Matrix4x4& vpMatrix, uint32_t color) {

	const int kSegmentCount = 36;
	const float kTwoPi = 2.0f * 3.14159265f;

	for (int axis = 0; axis < 3; ++axis) {
		for (int i = 0; i < kSegmentCount; ++i) {
			float theta1 = kTwoPi * i / kSegmentCount;
			float theta2 = kTwoPi * (i + 1) / kSegmentCount;

			Vector3 p1 = {};
			Vector3 p2 = {};

			// 各軸ごとに円を定義（XY平面、YZ平面、XZ平面）
			switch (axis) {
			case 0: // XY平面
				p1 = { sphere.center.x + cosf(theta1) * sphere.radius, sphere.center.y + sinf(theta1) * sphere.radius, sphere.center.z };
				p2 = { sphere.center.x + cosf(theta2) * sphere.radius, sphere.center.y + sinf(theta2) * sphere.radius, sphere.center.z };
				break;
			case 1: // YZ平面
				p1 = { sphere.center.x, sphere.center.y + cosf(theta1) * sphere.radius, sphere.center.z + sinf(theta1) * sphere.radius };
				p2 = { sphere.center.x, sphere.center.y + cosf(theta2) * sphere.radius, sphere.center.z + sinf(theta2) * sphere.radius };
				break;
			case 2: // XZ平面
				p1 = { sphere.center.x + cosf(theta1) * sphere.radius, sphere.center.y, sphere.center.z + sinf(theta1) * sphere.radius };
				p2 = { sphere.center.x + cosf(theta2) * sphere.radius, sphere.center.y, sphere.center.z + sinf(theta2) * sphere.radius };
				break;
			}

			// ワールド→スクリーン座標変換
			Vector3 screenP1 = Transform(Transform(p1, viewProjectionMatrix), vpMatrix);
			Vector3 screenP2 = Transform(Transform(p2, viewProjectionMatrix), vpMatrix);

			Novice::DrawLine(int(screenP1.x), int(screenP1.y), int(screenP2.x), int(screenP2.y), color);
		}
	}


}

void DrawGrid(const Matrix4x4& viewProjectionMatrix, const Matrix4x4& vpMatrix) {

	const int kGridHalfSize = 10;

	for (int i = -kGridHalfSize; i <= kGridHalfSize; ++i) {
		// 線の始点と終点（Z軸方向のライン）
		Vector3 startX = { float(i), 0.0f, float(-kGridHalfSize) };
		Vector3 endX = { float(i), 0.0f, float(kGridHalfSize) };

		// 線の始点と終点（X軸方向のライン）
		Vector3 startZ = { float(-kGridHalfSize), 0.0f, float(i) };
		Vector3 endZ = { float(kGridHalfSize),  0.0f, float(i) };

		// 変換 → スクリーン座標へ
		Vector3 sX = Transform(Transform(startX, viewProjectionMatrix), vpMatrix);
		Vector3 eX = Transform(Transform(endX, viewProjectionMatrix), vpMatrix);
		Vector3 sZ = Transform(Transform(startZ, viewProjectionMatrix), vpMatrix);
		Vector3 eZ = Transform(Transform(endZ, viewProjectionMatrix), vpMatrix);

		uint32_t color = (i == 0) ? 0xFF0000FF : 0xFFAAAAAA; // 原点の線は青、それ以外はグレー

		Novice::DrawLine(int(sX.x), int(sX.y), int(eX.x), int(eX.y), color); // Z軸線
		Novice::DrawLine(int(sZ.x), int(sZ.y), int(eZ.x), int(eZ.y), color); // X軸線
	}

}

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

	// 球体
	Sphere sphere = { {0.0f, 1.0f, 0.0f}, 1.0f };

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
		
		
		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///

		// 計算した数値を関数で表示する
	
		DrawGrid(viewProjectionMatrix, viewportMatrix);               // グリッド描画
		DrawSphere(sphere, viewProjectionMatrix, viewportMatrix, 0xFFFFFFFF);
		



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
