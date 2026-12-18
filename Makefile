BUILD_TYPE ?= Release
CMAKE_GENERATOR ?= Ninja
CMAKE_BUILD_PARALLEL_LEVEL ?= 1
export CMAKE_BUILD_PARALLEL_LEVEL
FILTER ?=
GTEST_FILTER_ARG := $(if $(FILTER),--gtest_filter=$(FILTER),)
PACKAGE_STAGE := $(CURDIR)/build/package-stage/pkg
PACKAGE_ARTIFACT_DIR := $(CURDIR)/build/package-artifacts
ROO_LANG_INDEX_VERSION ?= $(shell cat $(CURDIR)/VERSION)
ROO_LANG_INDEX_DIR := $(CURDIR)/build/indexes/roo-lang/$(ROO_LANG_INDEX_VERSION)
ROO_LANG_INDEX_PATH := $(ROO_LANG_INDEX_DIR)/symbols.edn
ROO_LANG_INDEX_INSTALL_DIR = $(DESTDIR)$(PREFIX)/share/roo/indexes/roo-lang/$(ROO_LANG_INDEX_VERSION)
ROO_REPOSITORY_PACKAGES := $(notdir $(patsubst %/package.edn,%,$(wildcard $(CURDIR)/pkg/*/package.edn)))
ROO_PACKAGE_COMMANDS := boodle lookup loom proof proofread roopl
GITHUB_PAGES_DOCS_DIR ?= $(CURDIR)/build/docs/github-pages
GITHUB_PAGES_PACKAGE_INDEXES = $(foreach package,$(ROO_REPOSITORY_PACKAGES),$(wildcard $(PACKAGE_REPOSITORY)/$(package)/*/symbols.edn))
GITHUB_PAGES_DOC_INDEXES = $(ROO_LANG_INDEX_INSTALL_DIR)/symbols.edn $(GITHUB_PAGES_PACKAGE_INDEXES)

LOCAL_PREFIX := $(HOME)/.local
PREFIX ?= $(LOCAL_PREFIX)
PACKAGE_REPOSITORY = $(DESTDIR)$(PREFIX)/share/roo/pkg
BOOTSTRAP_LOOM = $(CURDIR)/build/loom-bootstrap/build/$(LOOM_BINARY)

ROO_BUILD_TARGETS := configure configure-server-tests build bootstrap-loom package-artifacts relink dev-native-packages dev-native-package-links stage-packages install install-packages install-package-commands build-proof build-proof-command build-lookup build-roopl build-roo-lang-index audit-roo-lang-index build-proofread build-boodle build-github-pages-docs install-loom install-proof install-inpoots install-lookup install-roopl install-roo-lang-index install-proofread install-boodle install-i18n install-moordown install-spool install-workbook install-footsteps install-zoology install-soot install-voodoo install-wraparoo install-cli-trooper release test test\:all test\:support test\:lang test\:package test\:proof test\:inpoots test\:roopl test\:proofread test\:boodle test\:moordown test\:workbook test\:footsteps test\:soot test\:voodoo test\:wraparoo test\:i18n test\:spool test\:zoology test\:lookup test\:loom test\:cli-trooper test\:rooc test\:cli test\:roo-cli test\:loom-cli test\:lookup-cli test\:boodle-cli test\:benchmark test\:server clean
ROO_PACKAGE_COMMAND_INSTALL_TARGETS := $(addprefix install-command-,$(ROO_PACKAGE_COMMANDS))
ROO_BUILD_TARGETS += build-android-libroo build-android-libroo-package build-android-x86_64-tests test-android-x86_64 package-android-sdk package-android-arm64-sdk smoke-android-sdk
.PHONY: $(ROO_BUILD_TARGETS)
.PHONY: $(ROO_PACKAGE_COMMAND_INSTALL_TARGETS)

ROO_BUILD_LOCK_PATH := $(CURDIR)/.roo-build.lock
ROO_BUILD_LOCK_SCRIPT := $(CURDIR)/cmake/rooBuildLock.cmake
ROO_BUILD_MAKEFILE := $(abspath $(firstword $(MAKEFILE_LIST)))

define ROO_RUN_WITH_BUILD_LOCK
	@cmake \
		"-DROO_BUILD_LOCK_PATH=$(ROO_BUILD_LOCK_PATH)" \
		"-DROO_BUILD_MAKEFILE=$(ROO_BUILD_MAKEFILE)" \
		"-DROO_BUILD_TARGET=$@" \
		"-DROO_MAKE_PROGRAM=$(MAKE)" \
		"-DROO_SOURCE_DIR=$(CURDIR)" \
		-P "$(ROO_BUILD_LOCK_SCRIPT)"
endef

.PHONY: serve-github-pages-docs
serve-github-pages-docs:
	jekyll serve --source $(GITHUB_PAGES_DOCS_DIR) --destination $(CURDIR)/build/docs/github-pages-site

SUPPORT_TEST_BINARY := lib/libroo-support/test/testsupport
TEST_BINARY := lib/libroo/test/testroo
BENCHMARK_TEST_BINARY := lib/libroo/test/benchmarkroo
PACKAGE_TEST_BINARY := lib/libroo-package/test/testpackage
PROOF_TEST_BINARY := pkg/proof/test/testproof
INPOOTS_TEST_BINARY := pkg/inpoots/test/testinpoots
ROOC_TEST_BINARY := bin/rooc/test/testrooc
SERVER_TEST_BINARY := lib/libroo-server/test/testserver
LOOM_BINARY := loom
LOOKUP_BINARY := lookup
BOODLE_BINARY := boodle
ROOPL_BINARY := roopl
PROOF_NATIVE_LIBRARY := libproof-native.so
INPOOTS_NATIVE_LIBRARY := libinpoots-native.so
ROOPL_NATIVE_LIBRARY := libroopl-native.so
LOOKUP_NATIVE_LIBRARY := liblookup-native.so
PROOFREAD_NATIVE_LIBRARY := libproofread-native.so
ROO_CLI_TEST_NATIVE_LIBRARY := libroo-cli-test-native.so
PROOFREAD_BINARY := proofread
ifeq ($(OS),Windows_NT)
  SUPPORT_TEST_BINARY := lib/libroo-support/test/testsupport.exe
  TEST_BINARY := lib/libroo/test/testroo.exe
  BENCHMARK_TEST_BINARY := lib/libroo/test/benchmarkroo.exe
  PACKAGE_TEST_BINARY := lib/libroo-package/test/testpackage.exe
  PROOF_TEST_BINARY := pkg/proof/test/testproof.exe
  INPOOTS_TEST_BINARY := pkg/inpoots/test/testinpoots.exe
  ROOC_TEST_BINARY := bin/rooc/test/testrooc.exe
  SERVER_TEST_BINARY := lib/libroo-server/test/testserver.exe
  LOOM_BINARY := loom.exe
  LOOKUP_BINARY := lookup.exe
  BOODLE_BINARY := boodle.exe
  ROOPL_BINARY := roopl.exe
  PROOF_NATIVE_LIBRARY := proof-native.dll
  INPOOTS_NATIVE_LIBRARY := inpoots-native.dll
  ROOPL_NATIVE_LIBRARY := roopl-native.dll
  LOOKUP_NATIVE_LIBRARY := lookup-native.dll
  PROOFREAD_NATIVE_LIBRARY := proofread-native.dll
  ROO_CLI_TEST_NATIVE_LIBRARY := roo-cli-test-native.dll
  PROOFREAD_BINARY := proofread.exe
endif
ifeq ($(shell uname -s),Darwin)
  PROOF_NATIVE_LIBRARY := libproof-native.dylib
  INPOOTS_NATIVE_LIBRARY := libinpoots-native.dylib
  ROOPL_NATIVE_LIBRARY := libroopl-native.dylib
  LOOKUP_NATIVE_LIBRARY := liblookup-native.dylib
  PROOFREAD_NATIVE_LIBRARY := libproofread-native.dylib
  ROO_CLI_TEST_NATIVE_LIBRARY := libroo-cli-test-native.dylib
endif

ifeq ($(OS),Windows_NT)
  DEV_NATIVE_ARTIFACT = cmake -E copy_if_different $(1) $(2)
else
  DEV_NATIVE_ARTIFACT = cmake -E create_symlink $(1) $(2)
endif

RELINK_ARTIFACTS := \
	$(CURDIR)/build/roo \
	$(CURDIR)/build/rooc \
	$(CURDIR)/build/lib/libroo-support/libroo-support.a \
	$(CURDIR)/build/lib/libroo-support/libroo-support.so* \
	$(CURDIR)/build/lib/libroo-support/test/testsupport \
	$(CURDIR)/build/lib/libroo/libroo.a \
	$(CURDIR)/build/lib/libroo/libroo.so \
	$(CURDIR)/build/lib/libroo/test/testroo \
	$(CURDIR)/build/lib/libroo-package/libroo-package.a \
	$(CURDIR)/build/lib/libroo-package/libroo-package.so \
	$(CURDIR)/build/lib/libroo-package/test/libroo-package-test-native.so \
	$(CURDIR)/build/lib/libroo-package/test/testpackage \
	$(CURDIR)/build/lib/libroo-server/libroo-server.a \
	$(CURDIR)/build/lib/libroo-server/libroo-server.so \
	$(CURDIR)/build/lib/libroo-server/roo-server \
	$(CURDIR)/build/lib/libroo-server/test/testserver \
	$(CURDIR)/build/bin/rooc/test/testrooc \
	$(CURDIR)/build/pkg/proof/native/$(PROOF_NATIVE_LIBRARY) \
	$(CURDIR)/build/pkg/proof/native/libproof_native.a \
	$(CURDIR)/build/pkg/proof/test/testproof \
	$(CURDIR)/build/pkg/inpoots/native/$(INPOOTS_NATIVE_LIBRARY) \
	$(CURDIR)/build/pkg/roopl/native/$(ROOPL_NATIVE_LIBRARY) \
	$(CURDIR)/build/pkg/inpoots/test/testinpoots \
	$(CURDIR)/build/pkg/lookup/native/$(LOOKUP_NATIVE_LIBRARY) \
	$(CURDIR)/build/pkg/proofread/native/$(PROOFREAD_NATIVE_LIBRARY) \
	$(CURDIR)/build/pkg/proofread/proofread \
	$(CURDIR)/pkg/proof/native/$(PROOF_NATIVE_LIBRARY) \
	$(CURDIR)/pkg/inpoots/native/$(INPOOTS_NATIVE_LIBRARY) \
	$(CURDIR)/pkg/roopl/native/$(ROOPL_NATIVE_LIBRARY) \
	$(CURDIR)/pkg/lookup/native/$(LOOKUP_NATIVE_LIBRARY) \
	$(CURDIR)/pkg/proofread/native/$(PROOFREAD_NATIVE_LIBRARY)

ifeq ($(ROO_BUILD_LOCKED),1)

ANDROID_HOME ?= $(HOME)/Android/Sdk
ANDROID_NDK_VERSION ?= 29.0.14206865
ANDROID_API ?= 24
ANDROID_NDK_DIR ?= $(ANDROID_HOME)/ndk/$(ANDROID_NDK_VERSION)
ANDROID_ABI ?=
ANDROID_BUILD_TESTS ?= ON
ANDROID_BUILD_DIR ?= build
ANDROID_TEST_DEVICE_DIR ?= /data/local/tmp/roo-tests
ANDROID_TEST_TARGET ?= testroo
ANDROID_RELEASE_PLATFORM ?=
ANDROID_SDK_VERSION := $(shell sed -n '1p' $(CURDIR)/VERSION)
ANDROID_SDK_NAME := roo-$(ANDROID_SDK_VERSION)-$(ANDROID_RELEASE_PLATFORM)
ANDROID_SDK_STAGE_DIR := $(CURDIR)/dist/$(ANDROID_SDK_NAME)
ANDROID_SDK_ARCHIVE := $(CURDIR)/dist/$(ANDROID_SDK_NAME).tar.gz
ANDROID_SDK_SMOKE_DIR := $(CURDIR)/build-android-sdk-smoke

build-android-libroo:
	test -n "$(ANDROID_ABI)"
	test -f "$(ANDROID_NDK_DIR)/build/cmake/android.toolchain.cmake"
	cmake -S . -B $(ANDROID_BUILD_DIR) \
		-G "$(CMAKE_GENERATOR)" \
		-DCMAKE_TOOLCHAIN_FILE="$(ANDROID_NDK_DIR)/build/cmake/android.toolchain.cmake" \
		-DCMAKE_BUILD_TYPE=$(BUILD_TYPE) \
		-DANDROID_ABI=$(ANDROID_ABI) \
		-DANDROID_PLATFORM=android-$(ANDROID_API) \
		-DANDROID_STL=c++_shared \
		-DROO_BUILD_TESTS=$(ANDROID_BUILD_TESTS) \
		-DROO_SERVER_BUILD_TESTS=OFF \
		-DCMAKE_DISABLE_FIND_PACKAGE_GTest=ON \
		-DCMAKE_GTEST_DISCOVER_TESTS_DISCOVERY_MODE=PRE_TEST \
		-DROO_ANDROID_TEST_DEVICE_DIR="$(ANDROID_TEST_DEVICE_DIR)"
	cmake --build $(ANDROID_BUILD_DIR) --target roo_static roo_shared

build-android-libroo-package:
	cmake --build $(ANDROID_BUILD_DIR) --target roo-package_static roo-package_shared

build-android-x86_64-tests:
	cmake --build $(ANDROID_BUILD_DIR) --target $(ANDROID_TEST_TARGET)

test-android-x86_64:
	sh tools/ci/run-android-tests.sh \
		"$(CURDIR)/$(ANDROID_BUILD_DIR)" "$(ANDROID_NDK_DIR)" \
		"$(ANDROID_TEST_TARGET)" "$(ANDROID_TEST_DEVICE_DIR)"

package-android-arm64-sdk:
	$(MAKE) -f "$(ROO_BUILD_MAKEFILE)" --no-print-directory -j1 \
		ROO_BUILD_LOCKED=1 \
		ANDROID_HOME="$(ANDROID_HOME)" \
		ANDROID_ABI=arm64-v8a \
		ANDROID_RELEASE_PLATFORM=android-arm64 \
		ANDROID_BUILD_DIR=build-android-arm64 \
		CMAKE_BUILD_PARALLEL_LEVEL=1 \
		package-android-sdk

package-android-sdk: ANDROID_BUILD_TESTS = OFF
package-android-sdk: build-android-libroo build-android-libroo-package
	test -n "$(ANDROID_RELEASE_PLATFORM)"
	@if test -f "$(ANDROID_BUILD_DIR)/install_manifest_RooAndroidSDK.txt"; then \
		cp "$(ANDROID_BUILD_DIR)/install_manifest_RooAndroidSDK.txt" \
		   "$(ANDROID_BUILD_DIR)/previous-android-sdk-install.txt"; \
	else \
		: > "$(ANDROID_BUILD_DIR)/previous-android-sdk-install.txt"; \
		cmake -E rm -rf "$(ANDROID_SDK_STAGE_DIR)"; \
	fi
	cmake --install "$(ANDROID_BUILD_DIR)" --component RooAndroidSDK \
		--prefix "$(ANDROID_SDK_STAGE_DIR)"
	python3 tools/release/prune-android-sdk.py \
		"$(ANDROID_SDK_STAGE_DIR)" \
		"$(ANDROID_BUILD_DIR)/previous-android-sdk-install.txt" \
		"$(ANDROID_BUILD_DIR)/install_manifest_RooAndroidSDK.txt"
	cmake -E rm -f "$(ANDROID_BUILD_DIR)/previous-android-sdk-install.txt"
	sh tools/release/package-android-sdk.sh \
		"$(ANDROID_SDK_STAGE_DIR)" "$(ANDROID_RELEASE_PLATFORM)" \
		"$(ANDROID_ABI)" "$(ANDROID_API)" "$(ANDROID_NDK_VERSION)"

smoke-android-sdk:
	test -n "$(ANDROID_RELEASE_PLATFORM)"
	test -f "$(ANDROID_SDK_ARCHIVE)"
	test -f "$(ANDROID_NDK_DIR)/build/cmake/android.toolchain.cmake"
	cmake -E rm -rf "$(ANDROID_SDK_SMOKE_DIR)"
	cmake -E make_directory "$(ANDROID_SDK_SMOKE_DIR)"
	cmake -E chdir "$(ANDROID_SDK_SMOKE_DIR)" \
		cmake -E tar xzf "$(ANDROID_SDK_ARCHIVE)"
	cmake -S tools/release/android-sdk-smoke -B "$(ANDROID_SDK_SMOKE_DIR)/build" \
		-G "$(CMAKE_GENERATOR)" \
		-DCMAKE_TOOLCHAIN_FILE="$(ANDROID_NDK_DIR)/build/cmake/android.toolchain.cmake" \
		-DANDROID_ABI=$(ANDROID_ABI) \
		-DANDROID_PLATFORM=android-$(ANDROID_API) \
		-DANDROID_STL=c++_shared \
		-DCMAKE_PREFIX_PATH="$(ANDROID_SDK_SMOKE_DIR)/$(ANDROID_SDK_NAME)" \
		-DCMAKE_FIND_ROOT_PATH="$(ANDROID_SDK_SMOKE_DIR)/$(ANDROID_SDK_NAME)"
	cmake --build "$(ANDROID_SDK_SMOKE_DIR)/build" --target roo_android_sdk_smoke

configure:
	cmake -S . -B build \
		-G "$(CMAKE_GENERATOR)" \
		-DCMAKE_BUILD_TYPE=$(BUILD_TYPE) \
		-DCMAKE_INSTALL_PREFIX=$(PREFIX) \
		-DCMAKE_PREFIX_PATH=$(PREFIX) \
		-DROO_SERVER_BUILD_TESTS=OFF

configure-server-tests:
	cmake -S . -B build \
		-G "$(CMAKE_GENERATOR)" \
		-DCMAKE_BUILD_TYPE=$(BUILD_TYPE) \
		-DCMAKE_INSTALL_PREFIX=$(PREFIX) \
		-DCMAKE_PREFIX_PATH=$(PREFIX) \
		-DROO_SERVER_BUILD_TESTS=ON

build: configure
	cmake --build build
	$(MAKE) dev-native-package-links

bootstrap-loom: configure
	cmake --build build --target bootstrap_loom

relink: configure
	cmake -E rm -f $(RELINK_ARTIFACTS)
	cmake --build build
	$(MAKE) dev-native-package-links

dev-native-packages: configure
	cmake --build build --target proof_native inpoots_native roopl_native lookup_native proofread_native
	$(MAKE) dev-native-package-links

dev-native-package-links:
	cmake -E make_directory $(CURDIR)/pkg/proof/native
	cmake -E make_directory $(CURDIR)/pkg/inpoots/native
	cmake -E make_directory $(CURDIR)/pkg/roopl/native
	cmake -E make_directory $(CURDIR)/pkg/lookup/native
	cmake -E make_directory $(CURDIR)/pkg/proofread/native
	cmake -E rm -f $(CURDIR)/pkg/proof/native/$(PROOF_NATIVE_LIBRARY)
	cmake -E rm -f $(CURDIR)/pkg/inpoots/native/$(INPOOTS_NATIVE_LIBRARY)
	cmake -E rm -f $(CURDIR)/pkg/roopl/native/$(ROOPL_NATIVE_LIBRARY)
	cmake -E rm -f $(CURDIR)/pkg/lookup/native/$(LOOKUP_NATIVE_LIBRARY)
	cmake -E rm -f $(CURDIR)/pkg/proofread/native/$(PROOFREAD_NATIVE_LIBRARY)
	$(call DEV_NATIVE_ARTIFACT,$(CURDIR)/build/pkg/proof/native/$(PROOF_NATIVE_LIBRARY),$(CURDIR)/pkg/proof/native/$(PROOF_NATIVE_LIBRARY))
	$(call DEV_NATIVE_ARTIFACT,$(CURDIR)/build/pkg/inpoots/native/$(INPOOTS_NATIVE_LIBRARY),$(CURDIR)/pkg/inpoots/native/$(INPOOTS_NATIVE_LIBRARY))
	$(call DEV_NATIVE_ARTIFACT,$(CURDIR)/build/pkg/roopl/native/$(ROOPL_NATIVE_LIBRARY),$(CURDIR)/pkg/roopl/native/$(ROOPL_NATIVE_LIBRARY))
	$(call DEV_NATIVE_ARTIFACT,$(CURDIR)/build/pkg/lookup/native/$(LOOKUP_NATIVE_LIBRARY),$(CURDIR)/pkg/lookup/native/$(LOOKUP_NATIVE_LIBRARY))
	$(call DEV_NATIVE_ARTIFACT,$(CURDIR)/build/pkg/proofread/native/$(PROOFREAD_NATIVE_LIBRARY),$(CURDIR)/pkg/proofread/native/$(PROOFREAD_NATIVE_LIBRARY))

stage-packages: configure
	cmake --build build --target stage_packages

package-artifacts: configure
	cmake --build build --target package_artifacts

install-packages: bootstrap-loom
	$(MAKE) package-artifacts
	cmake -E make_directory $(PACKAGE_REPOSITORY)
	@set -e; for package in $(ROO_REPOSITORY_PACKAGES); do \
		$(BOOTSTRAP_LOOM) install \
			$(PACKAGE_ARTIFACT_DIR)/$$package \
			--package-repository $(PACKAGE_REPOSITORY); \
	done

install-repository-package-%: bootstrap-loom
	cmake --build build --target package_artifact_$*
	cmake -E make_directory $(PACKAGE_REPOSITORY)
	$(BOOTSTRAP_LOOM) install \
		$(PACKAGE_ARTIFACT_DIR)/$* \
		--package-repository $(PACKAGE_REPOSITORY)

define INSTALL_PACKAGE_COMMAND
	DESTDIR=$(DESTDIR) cmake --install $(CURDIR)/build/$(1)/build \
		--config $(BUILD_TYPE) \
		--prefix $(PREFIX)
endef

install-package-commands: $(ROO_PACKAGE_COMMAND_INSTALL_TARGETS)

install: build
	cmake --install build --config $(BUILD_TYPE) --prefix $(PREFIX) --component Unspecified
	$(MAKE) install-packages
	$(MAKE) install-package-commands
	$(MAKE) install-roo-lang-index
	@printf '\n'
	@printf '%s\n' '==> Roo installation completed successfully'
	@printf '    Install root: %s\n' '$(DESTDIR)$(PREFIX)'
	@printf '    Package repository: %s\n' '$(PACKAGE_REPOSITORY)'
	@printf '    Packages installed by Loom: %s\n' '$(words $(ROO_REPOSITORY_PACKAGES))'
	@printf '    Package commands installed: %s\n' '$(words $(ROO_PACKAGE_COMMANDS))'
	@printf '    Roo language index: %s\n' '$(ROO_LANG_INDEX_INSTALL_DIR)/symbols.edn'

install-command-loom: bootstrap-loom
	$(call INSTALL_PACKAGE_COMMAND,loom-bootstrap)

install-loom: install-repository-package-loom install-command-loom

build-proof: build stage-packages

build-proof-command: build stage-packages
	./build/rooc build $(PACKAGE_STAGE)/proof --build-dir $(CURDIR)/build/proof-install --name proof

install-command-proof: build-proof-command
	$(call INSTALL_PACKAGE_COMMAND,proof-install)

install-proof: install-repository-package-proof install-command-proof

install-inpoots: install-repository-package-inpoots

build-lookup: configure
	cmake --build build --target rooc_cli stage_packages
	./build/rooc build $(PACKAGE_STAGE)/lookup --build-dir $(CURDIR)/build/lookup-install --name lookup

build-roo-lang-index: build-lookup
	cmake -E make_directory $(ROO_LANG_INDEX_DIR)
	$(CURDIR)/build/lookup-install/build/$(LOOKUP_BINARY) index --root lib/libroo/include/roo/lang --root lib/libroo/src/roo/lang --package-name roo --package-version $(ROO_LANG_INDEX_VERSION) -o $(ROO_LANG_INDEX_PATH)

build-github-pages-docs:
	@test -f $(ROO_LANG_INDEX_INSTALL_DIR)/symbols.edn || { \
		printf 'Missing installed Roo language index: %s\n' '$(ROO_LANG_INDEX_INSTALL_DIR)/symbols.edn' >&2; \
		exit 1; \
	}
	@set -e; for package in $(ROO_REPOSITORY_PACKAGES); do \
		found=false; \
		for index in "$(PACKAGE_REPOSITORY)/$$package"/*/symbols.edn; do \
			if [ -f "$$index" ]; then found=true; break; fi; \
		done; \
		if [ "$$found" != true ]; then \
			printf 'Missing installed package index for %s under %s\n' "$$package" '$(PACKAGE_REPOSITORY)' >&2; \
			exit 1; \
		fi; \
	done
	cmake -E make_directory $(GITHUB_PAGES_DOCS_DIR)
	$(CURDIR)/build/boodle-install/build/$(BOODLE_BINARY) generate \
		--format github-pages \
		--publication-mode development \
		--publication-identity next \
		--package-group "The Roo Language:roo" \
		--package-group "Core Libraries:loom,lookup,proof,proofread,roopl" \
		--package-group "Packages:*" \
		--out $(GITHUB_PAGES_DOCS_DIR) \
		$(GITHUB_PAGES_DOC_INDEXES)

audit-roo-lang-index: build-roo-lang-index
	$(SHELL) $(CURDIR)/scripts/audit-roo-lang-index.sh $(CURDIR)/build/lookup-install/build/$(LOOKUP_BINARY) $(ROO_LANG_INDEX_PATH)

install-command-lookup: build-lookup
	$(call INSTALL_PACKAGE_COMMAND,lookup-install)

install-lookup: install-repository-package-lookup install-command-lookup

install-roo-lang-index: audit-roo-lang-index
	cmake -E make_directory $(ROO_LANG_INDEX_INSTALL_DIR)
	cmake -E copy_if_different $(ROO_LANG_INDEX_PATH) $(ROO_LANG_INDEX_INSTALL_DIR)/symbols.edn

build-proofread: build stage-packages
	./build/rooc build $(PACKAGE_STAGE)/proofread --build-dir $(CURDIR)/build/proofread-install --name proofread

install-command-proofread: build-proofread
	$(call INSTALL_PACKAGE_COMMAND,proofread-install)

install-proofread: install-repository-package-proofread install-command-proofread

build-boodle: build stage-packages
	./build/rooc build $(PACKAGE_STAGE)/boodle --build-dir $(CURDIR)/build/boodle-install --name boodle

install-command-boodle: build-boodle
	$(call INSTALL_PACKAGE_COMMAND,boodle-install)

install-boodle: install-repository-package-boodle install-command-boodle

build-roopl: build stage-packages
	./build/rooc build $(PACKAGE_STAGE)/roopl --build-dir $(CURDIR)/build/roopl-install --name roopl

install-command-roopl: build-roopl
	$(call INSTALL_PACKAGE_COMMAND,roopl-install)

install-roopl: install-repository-package-roopl install-command-roopl

install-i18n: install-repository-package-i18n

install-moordown: install-repository-package-moordown

install-spool: install-repository-package-spool

install-workbook: install-repository-package-workbook

install-footsteps: install-repository-package-footsteps

install-zoology: install-repository-package-zoology

install-soot: install-repository-package-soot

install-voodoo: install-repository-package-voodoo

install-wraparoo: install-repository-package-wraparoo

install-cli-trooper: install-repository-package-cli-trooper

release:
	sh $(CURDIR)/tools/release/package.sh $(VERSION)

test: test\:support test\:lang test\:package test\:proof test\:inpoots test\:roopl test\:proofread test\:boodle test\:moordown test\:workbook test\:footsteps test\:soot test\:voodoo test\:wraparoo test\:i18n test\:spool test\:zoology test\:lookup test\:loom test\:cli-trooper test\:rooc
test: test\:cli

test\:all: test\:support test\:lang test\:package test\:proof test\:inpoots test\:roopl test\:proofread test\:boodle test\:moordown test\:workbook test\:footsteps test\:soot test\:voodoo test\:wraparoo test\:i18n test\:spool test\:zoology test\:lookup test\:loom test\:cli-trooper test\:rooc test\:cli test\:server

test\:support: build
	cmake --build build --target testsupport
	./build/$(SUPPORT_TEST_BINARY) $(GTEST_FILTER_ARG)

test\:lang: build
	cmake --build build --target testroo
	./build/$(TEST_BINARY) $(GTEST_FILTER_ARG)

test\:package: build
	cmake --build build --target testpackage
	./build/$(PACKAGE_TEST_BINARY) $(GTEST_FILTER_ARG)

test\:proof: build
	cmake --build build --target testproof
	./build/$(PROOF_TEST_BINARY) $(GTEST_FILTER_ARG)
	cd $(PACKAGE_STAGE)/proof/test && $(CURDIR)/build/roo proof

test\:inpoots: build
	cmake --build build --target testinpoots
	./build/$(INPOOTS_TEST_BINARY) $(GTEST_FILTER_ARG)
	cd $(PACKAGE_STAGE)/inpoots/test && $(CURDIR)/build/roo proof

test\:roopl: build stage-packages
	cd $(PACKAGE_STAGE)/roopl/test && $(CURDIR)/build/roo proof

test\:proofread: configure
	cmake --build build --target roo_cli
	cmake --build build --target stage_packages
	cd $(PACKAGE_STAGE)/proofread/test && $(CURDIR)/build/roo proof

test\:boodle: build stage-packages
	cd $(PACKAGE_STAGE)/boodle/test && $(CURDIR)/build/roo proof

test\:moordown: build stage-packages
	cd $(PACKAGE_STAGE)/moordown/test && $(CURDIR)/build/roo proof

test\:workbook: build stage-packages
	cd $(PACKAGE_STAGE)/workbook/test && $(CURDIR)/build/roo proof

test\:footsteps: build stage-packages
	cd $(PACKAGE_STAGE)/footsteps/test && $(CURDIR)/build/roo proof

test\:soot: build stage-packages
	cd $(PACKAGE_STAGE)/soot/test && $(CURDIR)/build/roo proof

test\:voodoo: build stage-packages
	cd $(PACKAGE_STAGE)/voodoo/test && $(CURDIR)/build/roo proof

test\:wraparoo: build stage-packages
	cd $(PACKAGE_STAGE)/wraparoo/test && $(CURDIR)/build/roo proof

test\:i18n: build stage-packages
	cd $(PACKAGE_STAGE)/i18n/test && $(CURDIR)/build/roo proof

test\:spool: build stage-packages
	cd $(PACKAGE_STAGE)/spool/test && $(CURDIR)/build/roo proof

test\:zoology: build stage-packages
	cd $(PACKAGE_STAGE)/zoology/test && $(CURDIR)/build/roo proof

test\:lookup: build stage-packages
	cd $(PACKAGE_STAGE)/lookup && $(CURDIR)/build/roo proof

test\:loom: build stage-packages
	cd $(PACKAGE_STAGE)/loom/test && $(CURDIR)/build/roo proof

test\:cli-trooper: build stage-packages
	cd $(PACKAGE_STAGE)/cli-trooper/test && $(CURDIR)/build/roo proof

test\:rooc: configure
	cmake --build build --target testrooc
	./build/$(ROOC_TEST_BINARY) $(GTEST_FILTER_ARG)

test\:cli: test\:roo-cli test\:loom-cli test\:lookup-cli test\:boodle-cli

test\:roo-cli: build stage-packages
	ROO_PACKAGE_STAGE_ROOT=$(PACKAGE_STAGE) \
	ROO_TEST_NATIVE_LIBRARY=$(CURDIR)/build/bin/roo/test/$(ROO_CLI_TEST_NATIVE_LIBRARY) \
	sh $(CURDIR)/bin/roo/test/run-cli-tests.sh $(CURDIR)

test\:loom-cli: build stage-packages
	ROO_PACKAGE_STAGE_ROOT=$(PACKAGE_STAGE) sh $(CURDIR)/pkg/loom/test/run-cli-tests.sh $(CURDIR)

test\:lookup-cli: build stage-packages
	ROO_PACKAGE_STAGE_ROOT=$(PACKAGE_STAGE) sh $(CURDIR)/pkg/lookup/test/run-cli-tests.sh $(CURDIR)

test\:boodle-cli: build stage-packages
	ROO_PACKAGE_STAGE_ROOT=$(PACKAGE_STAGE) sh $(CURDIR)/pkg/boodle/test/run-cli-tests.sh $(CURDIR)

test\:benchmark: configure
	cmake --build build --target benchmarkroo
	./build/$(BENCHMARK_TEST_BINARY) --benchmark $(GTEST_FILTER_ARG)

test\:server: configure-server-tests
	cmake --build build --target testserver
	./build/$(SERVER_TEST_BINARY) $(GTEST_FILTER_ARG)

clean:
	rm -rf build

else

$(ROO_BUILD_TARGETS):
	$(ROO_RUN_WITH_BUILD_LOCK)

endif
