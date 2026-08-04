/**
 * Copyright (c) Intamixx 2026 - GPL-3.0-or-later
 */

#include "DistrhoUI.hpp"

#ifdef DISTRHO_OS_WASM
#include "DistrhoStandaloneUtils.hpp"
#endif

#include "ResizeHandle.hpp"
#include "veramobd.hpp"
#include "wstdcolors.hpp"

START_NAMESPACE_DISTRHO


// --------------------------------------------------------------------------------------------------------------------

enum HeavyParams
{
    HIGH_GAIN  = 0,
    HIGH_XOVER = 1,
    LOW_GAIN   = 2,
    LOW_XOVER  = 3,
    MID_GAIN   = 4,
};


// --------------------------------------------------------------------------------------------------------------------

class ImGuiPluginUI : public UI
{
    float lowGain  = 0.0f;
    float midGain  = 0.0f;
    float highGain = 0.0f;

    float lowXover  = 250.0f;
    float highXover = 2500.0f;

    uint32_t activeParameter = 0;


public:

    ImGuiPluginUI()
        : UI(DISTRHO_UI_DEFAULT_WIDTH,
             DISTRHO_UI_DEFAULT_HEIGHT)
    {
        ImGuiIO& io(ImGui::GetIO());

        ImFontConfig fc;
        fc.FontDataOwnedByAtlas = true;
        fc.OversampleH = 1;
        fc.OversampleV = 1;
        fc.PixelSnapH = true;


        io.Fonts->AddFontFromMemoryCompressedTTF(
            (void*)veramobd_compressed_data,
            veramobd_compressed_size,
            16.0f * getScaleFactor(),
            &fc
        );


        io.Fonts->AddFontFromMemoryCompressedTTF(
            (void*)veramobd_compressed_data,
            veramobd_compressed_size,
            21.0f * getScaleFactor(),
            &fc
        );


        io.Fonts->AddFontFromMemoryCompressedTTF(
            (void*)veramobd_compressed_data,
            veramobd_compressed_size,
            11.0f * getScaleFactor(),
            &fc
        );


        io.Fonts->AddFontFromMemoryCompressedTTF(
            (void*)veramobd_compressed_data,
            veramobd_compressed_size,
            12.5f * getScaleFactor(),
            &fc
        );

        io.Fonts->Build();
        io.FontDefault = io.Fonts->Fonts[1];
    }


// --------------------------------------------------------------------------------------------------------------------
// Parameter updates from DSP

    void parameterChanged(uint32_t index, float value) override
    {
        switch(index)
        {
        case HIGH_GAIN:
            highGain = value;
            break;

        case HIGH_XOVER:
            highXover = value;
            break;

        case LOW_GAIN:
            lowGain = value;
            break;

        case LOW_XOVER:
            lowXover = value;
            break;

        case MID_GAIN:
            midGain = value;
            break;

            default:
                return;
        }

        repaint();
    }


// --------------------------------------------------------------------------------------------------------------------

void clampCrossovers()
{
    constexpr float MIN_BAND = 1.0f;

    if (lowXover > highXover - MIN_BAND)
        lowXover = highXover - MIN_BAND;

    if (highXover < lowXover + MIN_BAND)
        highXover = lowXover + MIN_BAND;
}

    void onImGuiDisplay() override
    {
        const float width  = getWidth();
        const float height = getHeight();
        const float margin = 0.0f;

        const float scaleFactor = getScaleFactor();

#ifdef DISTRHO_OS_WASM
        static bool inputActive = false;
#endif

        ImGui::SetNextWindowPos(
            ImVec2(margin, margin)
        );

        ImGui::SetNextWindowSize(
            ImVec2(width - 2 * margin,
                   height - 2 * margin)
        );

        ImGuiStyle& style = ImGui::GetStyle();
        style.WindowTitleAlign = ImVec2(0.5f, 0.5f);
        style.Colors[ImGuiCol_TitleBgActive] = (ImVec4)WstdTitleBgActive;
        style.Colors[ImGuiCol_WindowBg] = (ImVec4)WstdWindowBg;
        ImGuiIO& io(ImGui::GetIO());
        ImFont* defaultFont = ImGui::GetFont();
        ImFont* titleBarFont = io.Fonts->Fonts[2];
        ImFont* smallFont = io.Fonts->Fonts[3];
        float dbstep = 0.1f;
        float hzstep = 20.0f;

        if(io.KeyShift)
        {
            dbstep = 0.01f;
            hzstep = 1.0f;
        }

        const float knobSize = 82.0f * scaleFactor;
        const float smallKnob = 70.0f * scaleFactor;
        //
        // Colours
        //

        auto lowActive = ColorBright(Red, lowGain);
        auto lowHover = ColorBright(RedBr, lowGain);
        auto midActive = ColorBright(Green, midGain);
        auto midHover = ColorBright(GreenBr, midGain);
        auto highActive = ColorBright(Blue, highGain);
        auto highHover = ColorBright(BlueBr, highGain);
	auto xoverActive = ColorBright(TextClr, 0.0f);
	auto xoverHover = ColorBright(TextClr, 15.0f);

        ImGui::PushFont(titleBarFont);
        if(ImGui::Begin(
            "INTAMIXX-LR4 ",
            nullptr,
            ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoCollapse))
        {
            ImGui::PushFont(defaultFont);

#ifdef DISTRHO_OS_WASM

            if(!inputActive)
            {
                ImGui::OpenPopup("Activate");
            }

            if(ImGui::BeginPopupModal(
                "Activate",
                nullptr,
                ImGuiWindowFlags_NoResize |
                ImGuiWindowFlags_NoMove))
            {

                if(ImGui::Button("OK",
                    ImVec2(80,0)))
                {
                    requestAudioInput();
                    inputActive = true;
                    ImGui::CloseCurrentPopup();
                }

                ImGui::EndPopup();
            }
#endif
            auto knobFlags = ImGuiKnobFlags_DoubleClickReset |
                ImGuiKnobFlags_ValueTooltip |
                ImGuiKnobFlags_NoInput |
                ImGuiKnobFlags_ValueTooltipHideOnClick;

            auto dbFlags = knobFlags |
                ImGuiKnobFlags_dB;

            auto hzFlags = knobFlags |
                ImGuiKnobFlags_Logarithmic;

            ImDrawList* draw = ImGui::GetWindowDrawList();
            //
            // Background panel
            //

            ImGui::PushStyleColor(
                ImGuiCol_FrameBg,
                ColorBright(
                    WstdWindowBg,
                    5.0f,
                    false)
            );

            draw->AddRectFilled(
                ImVec2(0,0),
                ImVec2(
                    ImGui::GetWindowWidth(),
                    ImGui::GetWindowHeight()),
                ImGui::GetColorU32(
                    ImGuiCol_FrameBg)
            );

            ImGui::PopStyleColor();
            //
            // Header
            //

            ImGui::PushStyleColor(
                ImGuiCol_Text,
                TextClr
            );

            CenterTextX(
                "   3-band Xover",
                knobSize
            );

            ImGui::PopStyleColor();
            ImGui::Dummy(
                ImVec2(
                    0,
                    12 * scaleFactor)
            );

            //
            // LOW SECTION
            //

            ImGui::BeginGroup();


            ImGui::PushStyleColor(
                ImGuiCol_ButtonActive,
                (ImVec4)lowActive);

            ImGui::PushStyleColor(
                ImGuiCol_ButtonHovered,
                (ImVec4)lowHover);

            ImGui::PushID(LOW_GAIN);

            if(ImGuiKnobs::Knob(
                "Low",
                &lowGain,
                -15.0f,
                15.0f,
                dbstep,
                "%.2fdB",
                ImGuiKnobVariant_SteppedTick,
                knobSize,
                dbFlags,
                7))
            {

                if(ImGui::IsItemActivated())
                {
                    activeParameter = LOW_GAIN;
                    editParameter(
                        LOW_GAIN,
                        true);
                }

                setParameterValue(
                    LOW_GAIN,
                    lowGain);
            }

            ImGui::PopID();
            ImGui::PopStyleColor(2);
            ImGui::SameLine();
            ImGui::PushStyleColor(
                ImGuiCol_ButtonActive,
                (ImVec4)xoverActive);
            ImGui::PushStyleColor(
                ImGuiCol_ButtonHovered,
                (ImVec4)xoverHover);
            ImGui::PushFont(smallFont);
            ImGui::PushID(LOW_XOVER);

            if(ImGuiKnobs::Knob(
                "Low Xover",
                &lowXover,
                1.0f,
                5000.0f,
                hzstep,
                "%.1fHz",
                ImGuiKnobVariant_SteppedTick,
                smallKnob,
                hzFlags,
                11))
            {

                if(ImGui::IsItemActivated())
                {
                    activeParameter = LOW_XOVER;
                    editParameter(
                        LOW_XOVER,
                        true);
                }

		clampCrossovers();
                setParameterValue(
                    LOW_XOVER,
                    lowXover);
            }

            ImGui::PopID();
            ImGui::PopFont();
            ImGui::PopStyleColor(2);
            ImGui::EndGroup();
            ImGui::Dummy(
                ImVec2(
                    0,
                    10 * scaleFactor)
            );
/////
            //
            // MID SECTION
            //

            ImGui::BeginGroup();


            ImGui::PushStyleColor(
                ImGuiCol_ButtonActive,
                (ImVec4)midActive);

            ImGui::PushStyleColor(
                ImGuiCol_ButtonHovered,
                (ImVec4)midHover);

            ImGui::PushID(MID_GAIN);

            if(ImGuiKnobs::Knob(
                "Mid",
                &midGain,
                -15.0f,
                15.0f,
                dbstep,
                "%.2fdB",
                ImGuiKnobVariant_SteppedTick,
                knobSize,
                dbFlags,
                7))
            {

                if(ImGui::IsItemActivated())
                {
                    activeParameter = MID_GAIN;

                    editParameter(
                        MID_GAIN,
                        true);
                }

                setParameterValue(
                    MID_GAIN,
                    midGain);
            }

            ImGui::PopID();
            ImGui::PopStyleColor(2);
            ImGui::EndGroup();
            ImGui::Dummy(
                ImVec2(
                    0,
                    10 * scaleFactor)
            );

            //
            // HIGH SECTION
            //

            ImGui::BeginGroup();
            ImGui::PushStyleColor(
                ImGuiCol_ButtonActive,
                (ImVec4)highActive);
            ImGui::PushStyleColor(
                ImGuiCol_ButtonHovered,
                (ImVec4)highHover);
            ImGui::PushID(HIGH_GAIN);
            if(ImGuiKnobs::Knob(
                "High",
                &highGain,
                -15.0f,
                15.0f,
                dbstep,
                "%.2fdB",
                ImGuiKnobVariant_SteppedTick,
                knobSize,
                dbFlags,
                7))
            {

                if(ImGui::IsItemActivated())
                {
                    activeParameter = HIGH_GAIN;

                    editParameter(
                        HIGH_GAIN,
                        true);
                }

		clampCrossovers();
                setParameterValue(
                    HIGH_GAIN,
                    highGain);
            }

            ImGui::PopID();
            ImGui::PopStyleColor(2);
            ImGui::SameLine();
            ImGui::PushStyleColor(
                ImGuiCol_ButtonActive,
                (ImVec4)xoverActive);
            ImGui::PushStyleColor(
                ImGuiCol_ButtonHovered,
                (ImVec4)xoverHover);
            ImGui::PushFont(smallFont);
            ImGui::PushID(HIGH_XOVER);

            if(ImGuiKnobs::Knob(
                "High Xover",
                &highXover,
                1.0f,
                20000.0f,
                hzstep,
                "%.1fHz",
                ImGuiKnobVariant_SteppedTick,
                smallKnob,
                hzFlags,
                11))
            {

                if(ImGui::IsItemActivated())
                {
                    activeParameter = HIGH_XOVER;

                    editParameter(
                        HIGH_XOVER,
                        true);
                }

                setParameterValue(
                    HIGH_XOVER,
                    highXover);
            }

            ImGui::PopID();
            ImGui::PopFont();
            ImGui::PopStyleColor(2);
            ImGui::EndGroup();

            //
            // Double click reset
            //

            if(ImGui::IsItemDeactivated())
            {
                switch(activeParameter)
                {
                    case LOW_GAIN:
                        if(ImGui::IsMouseDoubleClicked(0))
                            lowGain = 0.0f;
                        break;
                    case MID_GAIN:
                        if(ImGui::IsMouseDoubleClicked(0))
                            midGain = 0.0f;
                        break;
                    case HIGH_GAIN:
                        if(ImGui::IsMouseDoubleClicked(0))
                            highGain = 0.0f;
                        break;
                    case LOW_XOVER:
                        if(ImGui::IsMouseDoubleClicked(0))
                            lowXover = 250.0f;
                        break;
                    case HIGH_XOVER:
                        if(ImGui::IsMouseDoubleClicked(0))
                            highXover = 2500.0f;
                        break;
                }
                editParameter(
                    activeParameter,
                    false);
            }
            ImGui::PopFont();
        }
        ImGui::End();
        ImGui::PopFont();
    }

// --------------------------------------------------------------------------------------------------------------------

    DISTRHO_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ImGuiPluginUI)

};

// --------------------------------------------------------------------------------------------------------------------

UI* createUI()
{
    return new ImGuiPluginUI();
}

// --------------------------------------------------------------------------------------------------------------------

END_NAMESPACE_DISTRHO
