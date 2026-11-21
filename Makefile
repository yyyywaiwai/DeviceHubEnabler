THEOS ?= $(HOME)/theos
THEOS_PACKAGE_SCHEME = rootless
TARGET := iphone:clang:latest:17.0
ARCHS = arm64 arm64e

INSTALL_TARGET_PROCESSES = dtremotedisplayd

include $(THEOS)/makefiles/common.mk

TWEAK_NAME = DeviceHubEnabler
DeviceHubEnabler_FILES = Tweak.c
DeviceHubEnabler_LIBRARIES = substrate

include $(THEOS_MAKE_PATH)/tweak.mk
