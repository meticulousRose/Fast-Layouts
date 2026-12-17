module;

#include <ninxout.options_api/API.hpp>

export module OptionsAPI;

export namespace OptionsAPI {
    using ::OptionsAPI::addPreLevelSetting;
    using ::OptionsAPI::addMidLevelSetting;
    using ::OptionsAPI::addEditorLevelSetting;

    using ::OptionsAPI::addPreLevelSettingReactiveNumeric;
    using ::OptionsAPI::addMidLevelSettingReactiveNumeric;
    using ::OptionsAPI::addEditorLevelSettingReactiveNumeric;

    using ::OptionsAPI::addPreLevelSettingReactiveNonNumeric;
    using ::OptionsAPI::addMidLevelSettingReactiveNonNumeric;
    using ::OptionsAPI::addEditorLevelSettingReactiveNonNumeric;

    using ::OptionsAPI::addPreLevelLabeledButtonSetting;
    using ::OptionsAPI::addMidLevelLabeledButtonSetting;
    using ::OptionsAPI::addEditorLevelLabeledButtonSetting;

    using ::OptionsAPI::addPreLevelGeodeButtonWithCallbackSetting;
    using ::OptionsAPI::addMidLevelGeodeButtonWithCallbackSetting;
    using ::OptionsAPI::addEditorLevelGeodeButtonWithCallbackSetting;
}

export {
    using ::PreToggleCallback;
    using ::PreInitialCallback;
    using ::MidToggleCallback;
    using ::MidInitialCallback;
    using ::EditToggleCallback;
    using ::EditInitialCallback;

    using ::PreDoubleCallback;
    using ::PreInitialCallbackDouble;
    using ::MidDoubleCallback;
    using ::MidInitialCallbackDouble;
    using ::EditDoubleCallback;
    using ::EditInitialCallbackDouble;

    using ::PreLongCallback;
    using ::PreInitialCallbackLong;
    using ::MidLongCallback;
    using ::MidInitialCallbackLong;
    using ::EditLongCallback;
    using ::EditInitialCallbackLong;

    using ::PreStringCallback;
    using ::PreInitialCallbackString;
    using ::MidStringCallback;
    using ::MidInitialCallbackString;
    using ::EditStringCallback;
    using ::EditInitialCallbackString;
}