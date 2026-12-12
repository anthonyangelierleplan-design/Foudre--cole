#include "PluginEditor.h"

// Les couleurs de l'ecole (format 0xAARRGGBB : opacite, rouge, vert, bleu)
namespace couleurs
{
    const juce::Colour fond   { 0xff15171c };
    const juce::Colour titre  { 0xfff2c14e };   // jaune eclair
    const juce::Colour texte  { 0xffd8dde6 };
    const juce::Colour potard { 0xfff2c14e };
}

GainEditor::GainEditor (GainProcessor& p)
    : AudioProcessorEditor (&p),
      processeur (p),
      potardGain (0.0),                                     // le zero du potard = 0 dB
      attacheGain (p.parametres, "gain", potardGain)        // relie le potard au parametre "gain"
{
    // --- Le potard ---
    potardGain.setColour (juce::Slider::rotarySliderFillColourId, couleurs::potard);
    potardGain.setColour (juce::Slider::textBoxTextColourId, couleurs::texte);
    potardGain.setColour (juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    addAndMakeVisible (potardGain);   // sans cette ligne, le potard existe mais reste invisible

    // --- Son etiquette ---
    etiquetteGain.setText ("GAIN", juce::dontSendNotification);
    etiquetteGain.setJustificationType (juce::Justification::centred);
    etiquetteGain.setColour (juce::Label::textColourId, couleurs::texte);
    addAndMakeVisible (etiquetteGain);

    // --- Fenetre redimensionnable (regle de la gamme) ---
    setResizable (true, true);
    setResizeLimits (220, 260, 880, 1040);
    setSize (300, 360);   // taille a l'ouverture
}

void GainEditor::paint (juce::Graphics& g)
{
    g.fillAll (couleurs::fond);

    auto zone = getLocalBounds();
    const float echelle = getHeight() / 360.0f;   // le texte grossit avec la fenetre

    g.setColour (couleurs::titre);
    g.setFont (juce::FontOptions (22.0f * echelle, juce::Font::bold));
    g.drawText ("FOUDRE ECOLE", zone.removeFromTop (juce::roundToInt (50 * echelle)),
                juce::Justification::centred);

    g.setColour (couleurs::texte.withAlpha (0.6f));
    g.setFont (juce::FontOptions (13.0f * echelle));
    g.drawText (juce::String::fromUTF8 ("Leçon 1 : le gain"),
                zone.removeFromTop (juce::roundToInt (20 * echelle)),
                juce::Justification::centred);
}

void GainEditor::resized()
{
    // Tout est calcule en proportion de la taille : ca marche a toutes les tailles.
    const float echelle = getHeight() / 360.0f;
    auto zone = getLocalBounds();
    zone.removeFromTop (juce::roundToInt (80 * echelle));   // la place du titre

    etiquetteGain.setFont (juce::FontOptions (16.0f * echelle, juce::Font::bold));
    etiquetteGain.setBounds (zone.removeFromTop (juce::roundToInt (30 * echelle)));

    potardGain.setTextBoxStyle (juce::Slider::TextBoxBelow, false,
                                juce::roundToInt (90 * echelle), juce::roundToInt (22 * echelle));
    potardGain.setBounds (zone.reduced (juce::roundToInt (30 * echelle)));
}
