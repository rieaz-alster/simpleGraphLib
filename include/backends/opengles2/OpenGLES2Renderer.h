#ifndef _OPENGLES2RENDERER_H_
#define _OPENGLES2RENDERER_H_

#include "renderer.h"

class OpenGLES2Renderer : public Renderer
{
protected:
  	GLint COLOR_ARRAY, TEXTURE_ARRAY, VERTEX_ARRAY;
	int m_matrixView_stack_cursor;
	CGLMatrix *m_matrixView_stack[MATRIX_COUNT];
	CGLMatrix *m_matrixView;
	int m_matrixProj_stack_cursor;
	CGLMatrix *m_matrixProj_stack[MAT_PROJ_COUNT];
	CGLMatrix *m_matrixProj;
	CGLMatrix *m_matrixMVP;
	TGLES2Color m_colorTable[COLOR_COUNT];
	int	m_curBgColorIndex;
	int	m_curFgColorIndex;
	int m_clearColorIndex;
	CGLES2Font *m_curFont;

	char* m_vertexShader, *m_simpleVertexShader;
	char* m_fragmentShader, *m_fxaaFragmentShader, *m_hueShader;
	GLuint uiVertShader;
	GLuint uiFragShader;
	GLuint uiProgramObject;
	GLint i32MatViewLocation;
	GLint i32MatProjLocation;
	GLint m_isFontUniform;
	GLuint m_vbo[VBO_COUNT];
	GLuint m_vboLastCekSum[VBO_COUNT];
	GLuint m_currVboIt;
	GLfloat* m_vtxData;
	GLfloat* m_vtxTriData;
	GLfloat* m_vtxFontData;
	//GLfloat* m_matViewES2;
	//GLfloat* m_matProjES2;
	TGLES2Color m_colorForeground;
	TGLES2Color m_colorBackground;
	TGLES2TexCoord* m_texCoord;
	CAVITexture* m_texNone;
	CAVITexture* m_gdalTex;
	GLuint m_textureNoneId;
	GLuint m_lastTextureId;
	GLuint m_gdalTexId;
	uint8_t m_batchMode;
	int m_batchIdx;
	int m_batchTriIdx;
	int m_batchFontIdx;
	EGLDisplay m_eglDisplay;
	EGLSurface m_eglSurface;
	float m_lineWidth, m_aaWidth;
	bool m_isAntiAliasing;

	int m_currentTotalVtx;
	int m_totalVtx;
  float z_index;
  static float z_sum, z_reset;

	int m_jointType;
	CVector2 m_defaultCorner[2];
	int m_lineCapType;

	float m_orthoW, m_orthoH;

	CVector2* m_circlePoly;
	CVector2 m_corner0[MAX_POLYGON_VTX_COUNT];
	CVector2 m_corner1[MAX_POLYGON_VTX_COUNT];
	CVector2 m_cornerFill[128];

	void SetVertexShader(char* vtxContents);
	void SetFragmentShader(char* fragContents);
	void CreateProgramObject();
	void InitMatrix();
	void DeinitMatrix();
	virtual void InitColorTable();
	void InitVBO();
	void CreateVBO();
	void InitFont();
	void InitTexture();
	virtual void InitGLFunction();
	void InitShader(char* vtxContents, char* fragContents);

public:
	bool m_isBatch;
	bool m_isTriBatch;
	bool m_isFontBatch;
	Gles2GraphParam m_param;
	
	CGLES2Graph(void);
	~CGLES2Graph(void);
	void BindVBO(GLuint it);
	void Destroy();
	void Initialize();
	void Initialize(EGLDisplay display, EGLSurface surface);
	void Initialize(void* param);
	void Deinitialize();
	void StartBatch();
	void EndBatch();
	void StartTriBatch();
	void EndTriBatch();
	void StartFontBatch();
	void EndFontBatch();
	void ResetDraw();
	virtual void BeginDraw();
	virtual void EndDraw();
	virtual void EndDrawWithoutSwapBuffer();
	void Clear(float width, float height);
	void DrawDot(float x1, float y1);
	void DrawLine(float x1, float y1, float x2, float y2);
	void DrawLine(CVector2 * start, CVector2 * end);
	void DrawTexturedLines(GLES2Polygon polygon, int count, unsigned int mode = GL_LINE_LOOP, bool isDrawInside = true, bool isDrawOutside = true);
	void DrawLines(CVector2* pos, int count, unsigned int mode = 2);
	void DrawBezierCurve(CVector2 points[4], unsigned int mode = 3);
	void SetLineJointType(int type);
	void SetLineCapType(int type);
	void DrawCircle(float x1, float y1, float radius);
	void DrawCircle(CVector2 * position, float radius);
	void SetCircleEdgeCount(int edgeCount);
	void DrawRectangle(float x1, float y1, float x2, float y2);
	void DrawRectangle(CVector2 * position, float width, float height);
	void DrawTexturedRectangle(float x, float y, float w, float h, CAVITexture* texture, float tu1 = 0 , float tv1 = 0, float tu2 = 1, float tv2 = 1);
	void DrawTexturedRectangle(float x, float y, float w, float h, GLuint textureId, float tu1 = 0, float tv1 = 0, float tu2 = 1, float tv2 = 1, TGLES2Color* color = NULL, TGLES2Color* framecolor = NULL);
	void DrawBorderedRectangle(float x, float y, float w, float h, BorderedRectTexture borderedRectText);
	void DrawBorderedRectangle(CVector2 start, CVector2 end, BorderedRectTexture borderedRectText);
	void DrawTriangle(float x1, float y1, float x2, float y2, float x3, float y3);
	void DrawTriangle(CVector2 * position, float radius);
	void DrawTriangleFlipped(CVector2 * position, float radius);
	void DrawLegacyTriangle(float x1, float y1, float x2, float y2, float x3, float y3);
	void DrawPolygon(CVector2 * polygons[], int count);
	void DrawPolygon(CVector2 * polygons, int count);
	void DrawTexturedPolygon(CVector2* point, CAVITexture* texture, CVector2* uvMap, int count);
	void DrawTexturedPolygon(CVector2* point, CAVITexture* texture, CVector2* uvMap, int* colorRGBA, int* frameColorRGBA, int count);
	void DrawTexturedPolygon(CVector2* point, GLuint textureId	, CVector2* uvMap, TGLES2Color* color, TGLES2Color* framecolor, int count);
	void DrawTexturedPolygon(GLES2Polygon polygon, int count);
	void DrawString(const char *text, float x, float y, int alignment);
	void DrawString(const char *text, float x, float y, float yOffsetTop, float yOffsetBottom, int alignment = TEXT_LEFT);
	
	/* 3D */
	void DrawPolyhedral(CVector3* vertices, CVector3* color, int* faces, int faceCount);
	void DrawVertexData(float* vtxData, int vtxCount);
//	void DrawVectorVertexData(vector<float> vtxData);	//didisable, soalnya lemot

	/* GDAL */
	void DrawGDALController(CAviGdalController*, float offsetX, float offsetY, float offsetZ, bool isScaleToReal);
	void DrawGDALDataset(CAviGdalDatasetController*, float offsetX, float offsetY, float offsetZ, bool isScaleToReal);
	void DrawGDALRaster(CAviGdalRasterController*, float offsetX, float offsetY, float offsetZ, bool isScaleToReal);
	void PushGDALDataToVtx(CAviGdalRasterController* gdalRaster, int x, int y, float pixelOfstX, float pixelOfstY, float u, float v, bool isScaleToReal);

	void SetProjMatrix(int camIndex);
	void DisableDepthTest();
	void EnableDepthTest();

	void SwapFgBgColor();
	void SetLineWidth(float size);
	void SetBackgroundColor(int colorIndex);
	void SetForegroundColor(int colorIndex);
	void SetBackgroundColorRGBA(int r, int g, int b, int a);
	void SetForegroundColorRGBA(int r, int g, int b, int a);
	void SetClearColor(int colorIndex);

	CAVIFont * LoadFont(int fontType, int fontSize, bool bIsBold, bool bIsItalic);
	CAVIFont * LoadFont(const char* location, int size = 0);
	void SetFont(CAVIFont * font);
	void SetFontScale(float scale);
	void SetFontScale(float scaleX, float scaleY);
	void SetFontRescaledSize(int rescaledSize);
	void SetFontRescaledSize(int rescaledSizeX, int rescaledSizeY);
	void FreeFont(CAVIFont * font);
	void DrawFontAtlas(float x, float y);
	void SetFontSpacing(CVector2 spacing);

	void Project(float xSrc, float ySrc, int &xRes, int &yRes);
	void Project(float xSrc, float ySrc, float &xRes, float &yRes);
	void Project(CVector2 * position, float &xRes, float &yRes);
	//void UnProject(int xRes, int yRes, float &xSrc, float &ySrc);
	void Translate(float x, float y);
	void Translate(float x, float y, float z);
	void Rotate(float angle);
	void Rotate(float angle, int axisX, int axisY, int axisZ);
	void Scale(float x, float y);
	void Scale(float x, float y, float z);
	void Push();
	void Pop();
	void LoadIdentity();
	void Orthogonal(float width, float height);
	void Orthogonal(float xmin, float xmax, float ymin, float ymax, float zmin = -10000.f, float zmax = 10000.f);
	void Perspective(float fovy, float aspect, float zNear, float zFar);
	void Frustum(float left, float right, float bottom, float top, float near, float far);
	void RecalcMVP();

	void DrawQuad(float x, float y, float w, float h, float tu1, float tv1, float tu2, float tv2);
	void DrawQuad(float x, float y, float w, float h);
	void DrawChar(float x, float y, float w, float h, float tu1, float tv1, float tu2, float tv2);

	virtual void EnableStencil();
	virtual void BeginDrawStencil();
	virtual void DrawStencilPolygon(CVector2 * polygons, int count);
	virtual void EndDrawStencil();
	virtual void DisableStencil();

	CAVITexture* LoadTexture(char* fileName);
	CAVITexture* CreateTexture(GLuint texID, int width, int height);
	void SetTexture(CAVITexture* tex);
	void SetTextureById(GLuint texId);
	void FreeTexture(CAVITexture* tex);
	void SetTextureCoord(CVector2 * texCoord, int count);
	void SetAlpha(float alpha);
	void SetDisplay(EGLDisplay eglDisplay);
	void SetSurface(EGLSurface eglSurface);

	void PushVtxData(GLfloat positionX, GLfloat positionY, GLfloat positionZ, GLfloat uvMapU, GLfloat uvMapV, GLfloat colorR, GLfloat colorG, GLfloat colorB, GLfloat colorA);
	void PushTriVtxData(GLfloat* vtxData);

	void EnableAntiAliasing();
	void DisableAntiAliasing();

	void SetCullingArea(float xmin, float ymin, float xmax, float ymax);
	void EnableManualCulling();
	void DisableManualCulling();
	void DrawCullingArea();	//debug

	int GetTotalVtx();

	void SwapBuffer();

	GLuint GetProgram() {
		return uiProgramObject;
	}

	void SetZIndex(float z_index) { this->z_index = z_index; }
	float GetZIndex() { return this->z_index; }
	float GetZSum() { return this->z_sum; }

	void GenerateFBO(int width, int height, float z, GLuint& outFboId, GLuint& outTexId, GLuint& outQuadVboId, int& outPotW, int& outPotH);
	void BeginFBO(GLuint fboId, int width, int height, CGLES2GraphState& graphState);
	void EndFBO(const CGLES2GraphState& prevState);

	GLint& GetColorArray() { return COLOR_ARRAY; }
	GLint& GetTextureArray() { return TEXTURE_ARRAY; }
	GLint& GetVertexArray() { return VERTEX_ARRAY; }
	GLuint& GetLastTextureId() { return m_lastTextureId; }

	void CheckGLError();

	TGLES2Color GetCurrentBackgroundColor() { return m_colorBackground; }
	TGLES2Color GetCurrentForegroundColor() { return m_colorForeground; }

	int GetCurrentBackgroundColorIdx() { return m_curBgColorIndex; }
	int GetCurrentForegroundColorIdx() { return m_curFgColorIndex; }

	CAVIFont* GetFont() { return m_curFont; }
	float GetCurrentLineWidth() {
		GLfloat tmp;
		glGetFloatv(GL_LINE_WIDTH, &tmp);
		return tmp;
	}

	float GetOrthoW() { return m_orthoW; }
	float GetOrthoH() { return m_orthoH; }

protected:
	unsigned char* m_pixelBuffer;

	CGLES2TexturedLines* m_texLines;

	DWORD prevDrawTick;

	CVector2 m_cullingMax;
	CVector2 m_cullingMin;
	bool m_isManualCulling;
	GLfloat m_vtxBuffer[36];
	int m_vtxBufferIt;

	int m_circleEdgeCount;
};

#endif // _OPENGLES2RENDERER_H_