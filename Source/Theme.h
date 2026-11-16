#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

// Colour palette shared with Audio Mixer PRO, so both products look like they
// belong together. Values mirror the mixer's BG/PANEL/LINE/... constants.
namespace Theme
{
    inline juce::Colour bg()       { return juce::Colour (0xff0d0f13); }
    inline juce::Colour panel()    { return juce::Colour (0xff1a1e25); }
    inline juce::Colour panelHi()  { return juce::Colour (0xff222730); }
    inline juce::Colour track()    { return juce::Colour (0xff08090c); }
    inline juce::Colour line()     { return juce::Colour (0xff2f3641); }
    inline juce::Colour text()     { return juce::Colour (0xffd8dee7); }
    inline juce::Colour dim()      { return juce::Colour (0xff7c8696); }
    inline juce::Colour faint()    { return juce::Colour (0xff535c6a); }
    inline juce::Colour amber()    { return juce::Colour (0xffe09e37); }
    inline juce::Colour blue()     { return juce::Colour (0xff4c9ed6); }
    inline juce::Colour green()    { return juce::Colour (0xff56c07c); }
    inline juce::Colour red()      { return juce::Colour (0xffc4443a); }
    inline juce::Colour teal()     { return juce::Colour (0xff46b09a); }
    inline juce::Colour yellow()   { return juce::Colour (0xffd6b23e); }
}

// Default colours for the stock JUCE widgets. Applied per editor (not as the
// global default look-and-feel) so other plug-ins in the host are untouched.
class ThemeLookAndFeel : public juce::LookAndFeel_V4
{
public:
    ThemeLookAndFeel()
    {
        setColour (juce::ResizableWindow::backgroundColourId, Theme::bg());
        setColour (juce::DocumentWindow::backgroundColourId, Theme::bg());

        setColour (juce::TextButton::buttonColourId,   Theme::panelHi());
        setColour (juce::TextButton::buttonOnColourId, Theme::amber());
        setColour (juce::TextButton::textColourOffId,  Theme::text());
        setColour (juce::TextButton::textColourOnId,   Theme::bg());

        setColour (juce::ToggleButton::textColourId,        Theme::text());
        setColour (juce::ToggleButton::tickColourId,        Theme::green());
        setColour (juce::ToggleButton::tickDisabledColourId, Theme::faint());

        setColour (juce::ComboBox::backgroundColourId, Theme::track());
        setColour (juce::ComboBox::textColourId,       Theme::text());
        setColour (juce::ComboBox::outlineColourId,    Theme::line());
        setColour (juce::ComboBox::arrowColourId,      Theme::dim());
        setColour (juce::ComboBox::buttonColourId,     Theme::panelHi());

        setColour (juce::PopupMenu::backgroundColourId,             Theme::panel());
        setColour (juce::PopupMenu::textColourId,                   Theme::text());
        setColour (juce::PopupMenu::headerTextColourId,             Theme::dim());
        setColour (juce::PopupMenu::highlightedBackgroundColourId,  Theme::panelHi());
        setColour (juce::PopupMenu::highlightedTextColourId,        Theme::text());

        setColour (juce::Slider::backgroundColourId,          Theme::track());
        setColour (juce::Slider::trackColourId,               Theme::blue());
        setColour (juce::Slider::thumbColourId,               Theme::amber());
        setColour (juce::Slider::rotarySliderFillColourId,    Theme::amber());
        setColour (juce::Slider::rotarySliderOutlineColourId, Theme::line());
        setColour (juce::Slider::textBoxTextColourId,         Theme::text());
        setColour (juce::Slider::textBoxBackgroundColourId,   Theme::panel());
        setColour (juce::Slider::textBoxOutlineColourId,      Theme::line());

        setColour (juce::Label::textColourId, Theme::text());

        setColour (juce::TextEditor::backgroundColourId,       Theme::track());
        setColour (juce::TextEditor::textColourId,             Theme::text());
        setColour (juce::TextEditor::outlineColourId,          Theme::line());
        setColour (juce::TextEditor::focusedOutlineColourId,   Theme::amber());
        setColour (juce::TextEditor::highlightColourId,        Theme::amber().withAlpha (0.35f));

        setColour (juce::ListBox::backgroundColourId, Theme::panel());
        setColour (juce::ListBox::outlineColourId,    Theme::line());
        setColour (juce::ListBox::textColourId,       Theme::text());

        setColour (juce::ScrollBar::thumbColourId, Theme::line());
        setColour (juce::ScrollBar::trackColourId, Theme::track());

        setColour (juce::TabbedButtonBar::tabOutlineColourId, Theme::line());
        setColour (juce::TabbedComponent::outlineColourId,    Theme::line());

        setColour (juce::TooltipWindow::backgroundColourId, Theme::panel());
        setColour (juce::TooltipWindow::textColourId,       Theme::text());
        setColour (juce::TooltipWindow::outlineColourId,    Theme::line());
    }
};
