# ***************************************************************************
# Implemented using http://blog.inventic.eu/2012/08/qt-and-google-breakpad/
# as a the reference.
#
# Get Google Breakpad here: https://code.google.com/p/google-breakpad/
#
# The required breakpad sources have been copied into /src in order to make
# integration with the application smooth and easy.
#
# To use source from Google Breakpad SVN checkout instead, change $$PWDPATH/src
# to path where it was checked out.
#
# ***************************************************************************
PWDPATH = F:/Environment/Qt/5.15.2/Src/qtwebengine/src/3rdparty/chromium/third_party/breakpad/breakpad/src
INCLUDEPATH += $$PWDPATH
message($$PWDPATH)
# Windows
HEADERS += $$PWDPATH/common/windows/string_utils-inl.h
HEADERS += $$PWDPATH/common/windows/guid_string.h
HEADERS += $$PWDPATH/common/scoped_ptr.h
HEADERS += $$PWDPATH/client/windows/crash_generation/crash_generation_client.h
HEADERS += $$PWDPATH/client/windows/handler/exception_handler.h
HEADERS += $$PWDPATH/client/windows/common/ipc_protocol.h
HEADERS += $$PWDPATH/google_breakpad/common/minidump_format.h
HEADERS += $$PWDPATH/google_breakpad/common/breakpad_types.h


SOURCES += $$PWDPATH/client/windows/crash_generation/crash_generation_client.cc
SOURCES += $$PWDPATH/client/windows/handler/exception_handler.cc
SOURCES += $$PWDPATH/common/windows/string_utils.cc
SOURCES += $$PWDPATH/common/windows/guid_string.cc
