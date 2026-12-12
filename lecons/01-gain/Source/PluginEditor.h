#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"
#include "FoudreRegles.h"   // les regles de la gamme (dans le depot Foudre-core)

// =====================================================================
//  Un potard "a la Foudre" : un potard JUCE normal, plus le cran
//  magnetique au zero (il "colle" au zero quand on passe pres).
// =====================================================================
class PotardFoudre : public juce::Slider
{
public:
    explicit PotardFoudre (double zero = 0.0) : valeurZero (zero)
    {
        setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        setTextBoxStyle (juce::Slider::TextBoxBelow, false, 90, 22);
        setDoubleClickReturnValue (true, zero);   // double-clic = retour au zero
    }

    // JUCE appelle cette fonction a chaque mouvement de souris :
    // on peut "corriger" la valeur avant qu'elle soit appliquee.
    double snapValue (double valeurVoulue, DragMode) override
    {
        const double course = getMaximum() - getMinimum();
        const double zone   = foudre::regles::zoneCranZero * course;   // 2 % de la course
        if (std::abs (valeurVoulue - valeurZero) < zone)
            return valeurZero;                                          // on colle au zero
        return valeurVoulue;
    }

private:
    double valeurZero;
};

// =====================================================================
//  L'EDITEUR : la fenetre du plugin (ce qu'on voit dans Ableton).
// =====================================================================
class GainEditor : public juce::AudioProcessorEditor
{
public:
    explicit GainEditor (GainProcessor&);

    void paint (juce::Graphics&) override;   // dessine le fond, le titre...
    void resized() override;                 // place les elements quand la taille change

private:
    GainProcessor& processeur;

    PotardFoudre potardGain;
    juce::Label  etiquetteGain;

    // CORRECTION : le potard de pan et le bouton de phase
    PotardFoudre       potardPan;
    juce::Label        etiquettePan;
    juce::TextButton   boutonPhase;

    // "Attache" le potard au parametre : quand l'un bouge, l'autre suit.
    // Les attaches viennent APRES les potards (ordre de construction).
    juce::AudioProcessorValueTreeState::SliderAttachment attacheGain;
    juce::AudioProcessorValueTreeState::SliderAttachment attachePan;
    juce::AudioProcessorValueTreeState::ButtonAttachment attachePhase;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (GainEditor)
};
