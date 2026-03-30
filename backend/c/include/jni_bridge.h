#ifndef JNI_BRIDGE_H
#define JNI_BRIDGE_H

#include <jni.h>

// JNI function to tokenize input
JNIEXPORT jstring JNICALL Java_com_datascript_compiler_CCompilerBridge_tokenize
  (JNIEnv *, jobject, jstring);

// JNI function to parse tokens
JNIEXPORT jstring JNICALL Java_com_datascript_compiler_CCompilerBridge_parse
  (JNIEnv *, jobject, jstring);

#endif // JNI_BRIDGE_H
