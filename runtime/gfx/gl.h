/*
 * gfx/gl.h — GLES 3.1 entry points used by the reconstructed gfx:: engine.
 *
 * The reference libmain.so links against libGLESv3.so and calls GLES 3.1
 * entry points directly (program pipelines, glProgramUniform*, program
 * binaries, glGetActiveUniform*). On the NDK we prefer <GLES3/gl31.h>; for the
 * host compile-check stub (and NDK sysroots that only ship gl3.h) we declare
 * the small set of ES 3.1 entry points we need here.
 *
 * These declarations are unconditional and signature-compatible with the
 * standard headers, so re-declaring them where gl31.h already does is harmless.
 *
 * NOTE: some stub headers define GL_CURRENT_PROGRAM with the wrong value
 * (0x825D instead of 0x8B8D) and omit ES 3.1 tokens entirely. The renderer
 * therefore uses literal numeric constants (the reference values) defined in
 * gles3_renderer.cpp rather than relying on those macros.
 */
#pragma once

#if defined(__has_include)
#  if __has_include(<GLES3/gl31.h>)
#    include <GLES3/gl31.h>
#  elif __has_include(<GLES3/gl3.h>)
#    include <GLES3/gl3.h>
#  else
#    include <GLES3/gl.h>
#  endif
#else
#  include <GLES3/gl31.h>
#endif

extern "C" {
/* GLES 3.1 — declared unconditionally (compatible redeclaration). */
void glProgramUniform1i(GLuint program, GLint location, GLint v0);
void glProgramUniform1iv(GLuint program, GLint location, GLsizei count,
                         const GLint* value);
void glProgramUniform4iv(GLuint program, GLint location, GLsizei count,
                         const GLint* value);
void glProgramUniform4fv(GLuint program, GLint location, GLsizei count,
                         const GLfloat* value);
void glUniform1iv(GLint location, GLsizei count, const GLint* value);
void glUniform4iv(GLint location, GLsizei count, const GLint* value);
void glGetActiveUniform(GLuint program, GLuint index, GLsizei bufSize,
                        GLsizei* length, GLint* size, GLenum* type,
                        GLchar* name);
void glGetActiveUniformBlockiv(GLuint program, GLuint uniformBlockIndex,
                               GLenum pname, GLint* params);
void glDrawBuffers(GLsizei n, const GLenum* bufs);
void glBindFramebuffer(GLenum target, GLuint framebuffer);
void glFlush(void);
void glFramebufferTexture2D(GLenum target, GLenum attachment, GLenum textarget,
                            GLuint texture, GLint level);
void glFramebufferRenderbuffer(GLenum target, GLenum attachment,
                               GLenum renderbuffertarget,
                               GLuint renderbuffer);
void glEnable(GLenum cap);
void glDisable(GLenum cap);
}
