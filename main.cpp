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


//==============================================================
// 関数の作成
//==============================================================

Vector3 Cross(const Vector3& v1, const Vector3& v2) {
	return {
		v1.y * v2.z - v1.z * v2.y,
		v1.z * v2.x - v1.x * v2.z,
		v1.x * v2.y - v1.y * v2.x
	};
}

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

Vector3 Transform(const Vector3& v, const Matrix4x4& m) {
	float x = v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0] + m.m[3][0];
	float y = v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1] + m.m[3][1];
	float z = v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2] + m.m[3][2];
	float w = v.x * m.m[0][3] + v.y * m.m[1][3] + v.z * m.m[2][3] + m.m[3][3];

	if (w != 0.0f) {
		x /= w;
		y /= w;
		z /= w;
	}

	return { x, y, z };
}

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
Matrix4x4 MakeViewPortMatrix(float left, float top, float width, float height, float minDepth, float maxDepth) {

	Matrix4x4 result = {};

	result.m[0][0] = width / 2.0f;
	result.m[1][1] = -height / 2.0f;  // Y軸の反転に注意
	result.m[2][2] = maxDepth - minDepth;
	result.m[3][0] = left + width / 2.0f;
	result.m[3][1] = top + height / 2.0f;
	result.m[3][2] = minDepth;
	result.m[3][3] = 1.0f;

	return result;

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
	
	const int windowWidth = 1280;
	const int windowHeight = 720;


	// カメラの位置
	Vector3 cameraPosition = { 0.0f, 0.0f, -5.0f }; // 例えばZ方向に引いた位置

	// カメラの回転（未使用ならゼロでOK）
	Vector3 cameraRotate = { 0.0f, 0.0f, 0.0f };

	// スケーリングは1（カメラにはスケーリング不要）
	Vector3 scale = { 1.0f, 1.0f, 1.0f };

	// カメラ行列（ワールド空間上でのカメラの変換）
	Matrix4x4 cameraMatrix = MakeAffineMatrix(scale, cameraRotate, cameraPosition);

	// ビュー行列（カメラ行列の逆行列）
	Matrix4x4 viewMatrix = Inverse(cameraMatrix);

	float fovY = 0.45f;                              // 縦方向の視野角（ラジアン）
	float aspect = float(windowWidth) / float(windowHeight);  // アスペクト比
	float nearClip = 0.1f;                           // ニアクリップ面
	float farClip = 100.0f;                          // ファークリップ面

	Matrix4x4 projectionMatrix = MakePerspectiFovMatrix(fovY, aspect, nearClip, farClip);

	// 回転と移動（WS/ADキー用）
	Vector3 rotate{};
	Vector3 translate{};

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
		// Z軸方向に前進・後退（W/Sキー）
		if (keys[DIK_W]) translate.z += 0.1f;
		if (keys[DIK_S]) translate.z -= 0.1f;
		if (keys[DIK_A]) translate.x -= 0.1f;
		if (keys[DIK_D]) translate.x += 0.1f;

		rotate.y += 0.05f;
		

		// 各種行列の構成
		Matrix4x4 worldMatrix = MakeAffineMatrix({ 1.0f, 1.0f, 1.0f }, rotate, translate);
		cameraMatrix = MakeAffineMatrix({ 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.0f }, cameraPosition);
		viewMatrix = Inverse(cameraMatrix);
		projectionMatrix = MakePerspectiFovMatrix(0.45f, float(windowWidth) / float(windowHeight), 0.1f, 100.0f);

		Matrix4x4 worldViewProjectionMatrix = Multiply(worldMatrix, Multiply(viewMatrix, projectionMatrix));
		Matrix4x4 viewportMatrix = MakeViewPortMatrix(0, 0, float(windowWidth), float(windowHeight), 0.0f, 1.0f);

		Vector3 localVertices[3] = {
			{0.0f, 1.0f, 0.0f},
			{-1.0f, -1.0f, 0.0f},
			{1.0f, -1.0f, 0.0f}
		};

		Vector3 screenVertices[3];

		for (uint32_t i = 0; i < 3; i++) {
			Vector3 ndcVertex = Transform(localVertices[i], worldViewProjectionMatrix);
			screenVertices[i] = Transform(ndcVertex, viewportMatrix);
		}

		


		
		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///

		// 計算した数値を関数で表示する
	
		// 三角形描画
		Novice::DrawTriangle(
			int(screenVertices[0].x), int(screenVertices[0].y),
			int(screenVertices[1].x), int(screenVertices[1].y),
			int(screenVertices[2].x), int(screenVertices[2].y),
			RED, kFillModeSolid
		);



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
