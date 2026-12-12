#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

// =====================================================================
//  LE PROCESSEUR : la partie qui traite le son.
//  Ableton lui donne des blocs d'echantillons (par ex. 512 a la fois),
//  il les modifie et les rend. Il n'a rien a voir avec l'affichage.
// =====================================================================
class GainProcessor : public juce::AudioProcessor
{
public:
    GainProcessor();

    // --- Les 3 fonctions les plus importantes ---
    void prepareToPlay (double sampleRate, int samplesPerBlock) override;  // appelee avant de jouer
    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override; // LE traitement du son
    void releaseResources() override {}                                     // appelee a l'arret

    // --- L'interface graphique ---
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    // --- Sauvegarde des reglages dans le projet Ableton ---
    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    // --- Infos obligatoires (on n'y touchera presque jamais) ---
    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override  { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override    { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int) override {}
    const juce::String getProgramName (int) override { return {}; }
    void changeProgramName (int, const juce::String&) override {}

    // L'"armoire" qui range tous les parametres (potards) du plugin.
    // L'interface et Ableton viennent y lire et y ecrire.
    juce::AudioProcessorValueTreeState parametres;

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout creeLesParametres();

    // Le gain lisse : quand on tourne le potard, le volume glisse en douceur
    // au lieu de sauter d'un coup (sinon on entend des petits clics).
    juce::SmoothedValue<float> gainLisse;
    juce::SmoothedValue<float> panLisse;   // CORRECTION : le pan, lisse lui aussi

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (GainProcessor)
};
