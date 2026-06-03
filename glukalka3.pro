
HEADERS       = MyClass.h

SOURCES       = android_io.cpp \
		emulate.cpp \
                qt.cpp 
                


QMAKE_CXXFLAGS += -Wno-write-strings
QMAKE_CXXFLAGS += -Wno-unused-parameter
QMAKE_CXXFLAGS += -Wno-unused-variable


lessThan(QT_MAJOR_VERSION, 6):{
contains(QT_CONFIG, opengl):{
 message(Building with OpenGL support.)
 DEFINES += OPENGL
 HEADERS += qtgl.h
 QT += opengl
}
}

linux-*: {
 message(Building for Linux with Alsa support.)
	
     DEFINES += LINUX	
     SOURCES += oss.cpp
     LIBS += -lasound
      }

solaris-*: {
 message(Building for Solaris with Sun audio support.)
	
     DEFINES += SOLARIS
     SOURCES += solaris.cpp
      }

macx-*: {
 message(Building for MacOS with OpenAL support.)
	
     DEFINES += MACOSX
     SOURCES += openal.cpp

     QMAKE_LFLAGS += "-framework OpenAL"
      }

contains(QT_CONFIG, multimedia):{
 message(Building with multimedia support.)
 QT += multimedia
 HEADERS += qmultimedia.h
 DEFINES += MULTIMEDIA
}

lessThan(QT_MAJOR_VERSION, 5):{
contains(QT_CONFIG, webkit):{
 message(Building with webkit support.)
 QT += webkit
 DEFINES += WEBKIT
 QT += network
 HEADERS += download.h
}
}

greaterThan(QT_MAJOR_VERSION, 4):{
 DEFINES += WEBVIEW
 QT += network
 HEADERS += download.h
}


QT += widgets
QT += gui

TARGET = glukalka3

QMAKE_CXXFLAGS_RELEASE = -g -Wno-write-strings -DFAST -Wno-unused-parameter -Wno-missing-field-initializers -Wno-unused-variable -Wno-maybe-uninitialized  -Wno-stringop-truncation  -Wno-unused-but-set-variable  -Wno-sign-compare  -Wno-misleading-indentation

greaterThan(QT_MAJOR_VERSION, 5):{
QMAKE_CXXFLAGS_RELEASE += -std=c++17
}
