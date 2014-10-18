# Automatically generated makefile, created by the Introjucer
# Don't edit this file! Your changes will be overwritten when you re-save the Introjucer project!

ifndef CONFIG
  CONFIG=Debug
endif

ifeq ($(CONFIG),Debug)
  BINDIR := build
  LIBDIR := build
  OBJDIR := build/intermediate/Debug
  OUTDIR := build

  ifeq ($(TARGET_ARCH),)
    TARGET_ARCH := -march=native
  endif

  CPPFLAGS := $(DEPFLAGS) -D "LINUX=1" -D "DEBUG=1" -D "_DEBUG=1" -D "JUCER_LINUX_MAKE_7346DA2A=1" -I /usr/include -I /usr/include/freetype2 -I ../../JuceLibraryCode
  CFLAGS += $(CPPFLAGS) $(TARGET_ARCH) -g -ggdb -O0
  CXXFLAGS += $(CFLAGS) -I../../yaml-cpp-0.2.5/include
  LDFLAGS += $(TARGET_ARCH) -L$(BINDIR) -L$(LIBDIR) -L/usr/X11R6/lib/ -lGL -lX11 -lXext -lXinerama -ldl -lfreetype -lpthread -lrt 
  LDDEPS :=
  RESFLAGS :=  -D "LINUX=1" -D "DEBUG=1" -D "_DEBUG=1" -D "JUCER_LINUX_MAKE_7346DA2A=1" -I /usr/include -I /usr/include/freetype2 -I ../../JuceLibraryCode
  TARGET := AccountCtrl
  BLDCMD = $(CXX) -o $(OUTDIR)/$(TARGET) $(OBJECTS) $(LDFLAGS) $(RESOURCES) $(TARGET_ARCH)
endif

ifeq ($(CONFIG),Release)
  BINDIR := build
  LIBDIR := build
  OBJDIR := build/intermediate/Release
  OUTDIR := build

  ifeq ($(TARGET_ARCH),)
    TARGET_ARCH := -march=native
  endif

  CPPFLAGS := $(DEPFLAGS) -D "LINUX=1" -D "NDEBUG=1" -D "JUCER_LINUX_MAKE_7346DA2A=1" -I /usr/include -I /usr/include/freetype2 -I ../../JuceLibraryCode
  CFLAGS += $(CPPFLAGS) $(TARGET_ARCH) -Os
  CXXFLAGS += $(CFLAGS) -I../../yaml-cpp-0.2.5/include
  LDFLAGS += $(TARGET_ARCH) -L$(BINDIR) -L$(LIBDIR) -fvisibility=hidden -L/usr/X11R6/lib/ -lGL -lX11 -lXext -lXinerama -ldl -lfreetype -lpthread -lrt 
  LDDEPS :=
  RESFLAGS :=  -D "LINUX=1" -D "NDEBUG=1" -D "JUCER_LINUX_MAKE_7346DA2A=1" -I /usr/include -I /usr/include/freetype2 -I ../../JuceLibraryCode
  TARGET := AccountCtrl
  BLDCMD = $(CXX) -o $(OUTDIR)/$(TARGET) $(OBJECTS) $(LDFLAGS) $(RESOURCES) $(TARGET_ARCH)
endif

# (this disables dependency generation if multiple architectures are set)
DEPFLAGS := $(if $(word 2, $(TARGET_ARCH)), , -MMD)

OBJECTS := \
  $(OBJDIR)/regex_762de20d.o \
  $(OBJDIR)/scalar_faba0430.o \
  $(OBJDIR)/scanner_c970d404.o \
  $(OBJDIR)/scanscalar_643b32ed.o \
  $(OBJDIR)/scantag_ff67d283.o \
  $(OBJDIR)/scantoken_a4fe0862.o \
  $(OBJDIR)/sequence_ff6cc1c5.o \
  $(OBJDIR)/simplekey_61ef5b3.o \
  $(OBJDIR)/stream_46a749c4.o \
  $(OBJDIR)/tag_d29d4020.o \
  $(OBJDIR)/conversion_9a7a24da.o \
  $(OBJDIR)/emitter_7e9d6174.o \
  $(OBJDIR)/emitterstate_36eae767.o \
  $(OBJDIR)/emitterutils_f9c42387.o \
  $(OBJDIR)/exp_e0de1123.o \
  $(OBJDIR)/iterator_eeb633f2.o \
  $(OBJDIR)/map_60d074e2.o \
  $(OBJDIR)/node_f42b2f06.o \
  $(OBJDIR)/null_3f99fc0b.o \
  $(OBJDIR)/ostream_77dc1e35.o \
  $(OBJDIR)/parser_5467cee3.o \
  $(OBJDIR)/parserstate_2d068758.o \
  $(OBJDIR)/aliascontent_79903aad.o \
  $(OBJDIR)/Account_37f6fc0e.o \
  $(OBJDIR)/AccountOverview_566f7027.o \
  $(OBJDIR)/AccountView_93266bd3.o \
  $(OBJDIR)/AddAccountDialog_8778f3d.o \
  $(OBJDIR)/ApplyBudgetDialog_c17f675c.o \
  $(OBJDIR)/Budget_3ca44e.o \
  $(OBJDIR)/DataBase_71037aa4.o \
  $(OBJDIR)/DateComp_4eb8fe6.o \
  $(OBJDIR)/dateObj_85344a6a.o \
  $(OBJDIR)/DeleteAccountDialog_e89fff4b.o \
  $(OBJDIR)/Main_90ebc5c2.o \
  $(OBJDIR)/MainComponent_a6ffb4a5.o \
  $(OBJDIR)/MainWindow_499ac812.o \
  $(OBJDIR)/MoveMoneyDialog_7c2a4a78.o \
  $(OBJDIR)/NewPostCom_2d0a340a.o \
  $(OBJDIR)/NewPostDialog_d61fc329.o \
  $(OBJDIR)/Options_f00457ff.o \
  $(OBJDIR)/Post_be8b8d29.o \
  $(OBJDIR)/PostView_ac86f76e.o \
  $(OBJDIR)/RenameAccountDialog_d2584618.o \
  $(OBJDIR)/TransactionView_63c4bd84.o \
  $(OBJDIR)/UnboundGroup_2f0b9283.o \
  $(OBJDIR)/juce_core_5f5a3bad.o \
  $(OBJDIR)/juce_cryptography_55e5c007.o \
  $(OBJDIR)/juce_data_structures_7e517fa9.o \
  $(OBJDIR)/juce_events_88dd09a1.o \
  $(OBJDIR)/juce_graphics_29b23085.o \
  $(OBJDIR)/juce_gui_basics_a9efcd81.o \
  $(OBJDIR)/juce_gui_extra_a9396b49.o \
  $(OBJDIR)/juce_opengl_492531cd.o \

.PHONY: clean

$(OUTDIR)/$(TARGET): $(OBJECTS) $(LDDEPS) $(RESOURCES)
	@echo Linking AccountCtrl
	-@mkdir -p $(BINDIR)
	-@mkdir -p $(LIBDIR)
	-@mkdir -p $(OUTDIR)
	@$(BLDCMD)

clean:
	@echo Cleaning AccountCtrl
	-@rm -f $(OUTDIR)/$(TARGET)
	-@rm -rf $(OBJDIR)/*
	-@rm -rf $(OBJDIR)

strip:
	@echo Stripping AccountCtrl
	-@strip --strip-unneeded $(OUTDIR)/$(TARGET)

$(OBJDIR)/regex_762de20d.o: ../../yaml-cpp-0.2.5/src/regex.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling regex.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/scalar_faba0430.o: ../../yaml-cpp-0.2.5/src/scalar.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling scalar.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/scanner_c970d404.o: ../../yaml-cpp-0.2.5/src/scanner.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling scanner.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/scanscalar_643b32ed.o: ../../yaml-cpp-0.2.5/src/scanscalar.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling scanscalar.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/scantag_ff67d283.o: ../../yaml-cpp-0.2.5/src/scantag.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling scantag.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/scantoken_a4fe0862.o: ../../yaml-cpp-0.2.5/src/scantoken.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling scantoken.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/sequence_ff6cc1c5.o: ../../yaml-cpp-0.2.5/src/sequence.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling sequence.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/simplekey_61ef5b3.o: ../../yaml-cpp-0.2.5/src/simplekey.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling simplekey.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/stream_46a749c4.o: ../../yaml-cpp-0.2.5/src/stream.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling stream.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/tag_d29d4020.o: ../../yaml-cpp-0.2.5/src/tag.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling tag.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/conversion_9a7a24da.o: ../../yaml-cpp-0.2.5/src/conversion.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling conversion.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/emitter_7e9d6174.o: ../../yaml-cpp-0.2.5/src/emitter.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling emitter.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/emitterstate_36eae767.o: ../../yaml-cpp-0.2.5/src/emitterstate.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling emitterstate.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/emitterutils_f9c42387.o: ../../yaml-cpp-0.2.5/src/emitterutils.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling emitterutils.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/exp_e0de1123.o: ../../yaml-cpp-0.2.5/src/exp.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling exp.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/iterator_eeb633f2.o: ../../yaml-cpp-0.2.5/src/iterator.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling iterator.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/map_60d074e2.o: ../../yaml-cpp-0.2.5/src/map.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling map.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/node_f42b2f06.o: ../../yaml-cpp-0.2.5/src/node.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling node.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/null_3f99fc0b.o: ../../yaml-cpp-0.2.5/src/null.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling null.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/ostream_77dc1e35.o: ../../yaml-cpp-0.2.5/src/ostream.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling ostream.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/parser_5467cee3.o: ../../yaml-cpp-0.2.5/src/parser.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling parser.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/parserstate_2d068758.o: ../../yaml-cpp-0.2.5/src/parserstate.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling parserstate.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/aliascontent_79903aad.o: ../../yaml-cpp-0.2.5/src/aliascontent.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling aliascontent.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/Account_37f6fc0e.o: ../../Source/Account.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling Account.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/AccountOverview_566f7027.o: ../../Source/AccountOverview.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling AccountOverview.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/AccountView_93266bd3.o: ../../Source/AccountView.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling AccountView.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/AddAccountDialog_8778f3d.o: ../../Source/AddAccountDialog.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling AddAccountDialog.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/ApplyBudgetDialog_c17f675c.o: ../../Source/ApplyBudgetDialog.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling ApplyBudgetDialog.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/Budget_3ca44e.o: ../../Source/Budget.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling Budget.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/DataBase_71037aa4.o: ../../Source/DataBase.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling DataBase.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/DateComp_4eb8fe6.o: ../../Source/DateComp.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling DateComp.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/dateObj_85344a6a.o: ../../Source/dateObj.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling dateObj.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/DeleteAccountDialog_e89fff4b.o: ../../Source/DeleteAccountDialog.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling DeleteAccountDialog.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/Main_90ebc5c2.o: ../../Source/Main.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling Main.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/MainComponent_a6ffb4a5.o: ../../Source/MainComponent.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling MainComponent.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/MainWindow_499ac812.o: ../../Source/MainWindow.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling MainWindow.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/MoveMoneyDialog_7c2a4a78.o: ../../Source/MoveMoneyDialog.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling MoveMoneyDialog.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/NewPostCom_2d0a340a.o: ../../Source/NewPostCom.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling NewPostCom.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/NewPostDialog_d61fc329.o: ../../Source/NewPostDialog.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling NewPostDialog.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/Options_f00457ff.o: ../../Source/Options.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling Options.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/Post_be8b8d29.o: ../../Source/Post.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling Post.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/PostView_ac86f76e.o: ../../Source/PostView.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling PostView.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/RenameAccountDialog_d2584618.o: ../../Source/RenameAccountDialog.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling RenameAccountDialog.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/TransactionView_63c4bd84.o: ../../Source/TransactionView.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling TransactionView.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/UnboundGroup_2f0b9283.o: ../../Source/UnboundGroup.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling UnboundGroup.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/juce_core_5f5a3bad.o: ../../../juce/modules/juce_core/juce_core.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling juce_core.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/juce_cryptography_55e5c007.o: ../../../juce/modules/juce_cryptography/juce_cryptography.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling juce_cryptography.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/juce_data_structures_7e517fa9.o: ../../../juce/modules/juce_data_structures/juce_data_structures.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling juce_data_structures.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/juce_events_88dd09a1.o: ../../../juce/modules/juce_events/juce_events.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling juce_events.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/juce_graphics_29b23085.o: ../../../juce/modules/juce_graphics/juce_graphics.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling juce_graphics.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/juce_gui_basics_a9efcd81.o: ../../../juce/modules/juce_gui_basics/juce_gui_basics.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling juce_gui_basics.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/juce_gui_extra_a9396b49.o: ../../../juce/modules/juce_gui_extra/juce_gui_extra.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling juce_gui_extra.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

$(OBJDIR)/juce_opengl_492531cd.o: ../../../juce/modules/juce_opengl/juce_opengl.cpp
	-@mkdir -p $(OBJDIR)
	@echo "Compiling juce_opengl.cpp"
	@$(CXX) $(CXXFLAGS) -o "$@" -c "$<"

-include $(OBJECTS:%.o=%.d)
