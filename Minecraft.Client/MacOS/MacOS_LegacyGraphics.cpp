#include "stdafx.h"
#include "../../Minecraft.World/FloatBuffer.h"
#include "../../Minecraft.World/IntBuffer.h"

class FloatBuffer;

C_4JProfile ProfileManager;

void glAlphaFunc(int, float) {}
void glBindTexture(int, int texture) { RenderManager.TextureBind(texture); }
void glBlendFunc(int, int) {}
void glCallList(int list) { RenderManager.CBuffCall(list); }
void glCallLists(IntBuffer *lists) { if (lists) for (unsigned int i = 0; i < lists->limit(); ++i) RenderManager.CBuffCall(lists->get(i)); }
void glClear(int flags) { RenderManager.Clear(flags); }
void glClearColor(float r, float g, float b, float a) {
    const float color[4] = {r, g, b, a};
    RenderManager.SetClearColour(color);
}
void glCullFace(int direction) { RenderManager.StateSetFaceCullCW(direction == GL_BACK); }
void glColor3f(float, float, float) {}
void glColor4f(float, float, float, float) {}
void glColorMask(bool, bool, bool, bool) {}
void glDeleteTextures(int texture) { RenderManager.TextureFree(texture); }
void glDeleteLists(int first, int count) { RenderManager.CBuffDelete(first, count); }
void glDepthFunc(int) {}
void glDepthMask(bool) {}
void glDisable(int) {}
void glEnable(int) {}
void glEndList(int) { RenderManager.CBuffEnd(); }
void glFog(int, FloatBuffer *) {}
void glFogf(int, float) {}
void glFogi(int, int) {}
void glGetFloat(int type, FloatBuffer *buffer) { if (buffer) std::memcpy(buffer->_getDataPointer(), RenderManager.MatrixGet(type), 64); }
void glLineWidth(float) {}
int glGenLists(int count) { return RenderManager.CBuffCreate(count); }
int glGenTextures() { return RenderManager.TextureCreate(); }
void glLight(int light, int mode, FloatBuffer *values) {
    if (!values) return;
    const int index = light == GL_LIGHT0 ? 0 : light == GL_LIGHT1 ? 1 : -1;
    if (index < 0) return;
    float *data = values->_getDataPointer();
    if (mode == GL_POSITION) RenderManager.StateSetLightDirection(index, data[0], data[1], data[2]);
    else if (mode == GL_DIFFUSE) RenderManager.StateSetLightColour(index, data[0], data[1], data[2]);
}
void glLightModel(int mode, FloatBuffer *values) {
    if (mode == GL_LIGHT_MODEL_AMBIENT && values) { float *data = values->_getDataPointer(); RenderManager.StateSetLightAmbientColour(data[0], data[1], data[2]); }
}
void glLoadIdentity() { RenderManager.MatrixSetIdentity(); }
void glMatrixMode(int mode) { RenderManager.MatrixMode(mode); }
void glMultiTexCoord2f(int, float, float) {}
void glNewList(int list, int) { RenderManager.CBuffStart(list); }
void glOrtho(float, float, float, float, float, float) {}
void glPolygonOffset(float, float) {}
void glPopMatrix() { RenderManager.MatrixPop(); }
void glPushMatrix() { RenderManager.MatrixPush(); }
void glRotatef(float, float, float, float) {}
void glScaled(double, double, double) {}
void glScalef(float, float, float) {}
void glTexGen(int, int, FloatBuffer *) {}
void glTexParameteri(int, int, int) {}
void glTranslatef(float, float, float) {}
void glViewport(int x, int y, int width, int height) {
    RenderManager.StateSetViewport(C4JRender::VIEWPORT_TYPE_FULLSCREEN);
    (void)x; (void)y; (void)width; (void)height;
}
void gluPerspective(float, float, float, float) {}
void Display::update() {}
void Display::swapBuffers() {}

int C_4JProfile::GetPrimaryPad() { return 0; }

void MemSect(int) {}
void PIXEndNamedEvent() {}
void PIXAddNamedCounter(int, char *, ...) {}
void PIXBeginNamedEvent(int, char *, ...) {}
void PIXSetMarkerDeprecated(int, char *, ...) {}
void XMemSet(void *destination, int value, unsigned long size) {
    std::memset(destination, value, static_cast<std::size_t>(size));
}
DWORD XGetLanguage() { return 0; }
