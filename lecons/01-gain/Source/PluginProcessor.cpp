#include "PluginProcessor.h"
#include "PluginEditor.h"

// ---------------------------------------------------------------------
//  1) On declare les parametres (les potards) du plugin.
//     Chaque parametre a : un identifiant, un nom, une plage, une valeur
//     de depart.
// ---------------------------------------------------------------------
juce::AudioProcessorValueTreeState::ParameterLayout GainProcessor::creeLesParametres()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "gain", 1 },               // identifiant (ne jamais le changer ensuite)
        "Gain",                                         // nom affiche dans Ableton
        juce::NormalisableRange<float> (-24.0f, 12.0f, 0.1f), // de -24 dB a +12 dB, par pas de 0,1
        0.0f,                                           // DEMARRAGE NEUTRE : 0 dB = le son ne change pas
        juce::AudioParameterFloatAttributes().withLabel ("dB")));

    // --- CORRECTION EXERCICE : le panoramique ---
    layout.add (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "pan", 1 },
        "Pan",
        juce::NormalisableRange<float> (-100.0f, 100.0f, 1.0f), // -100 = tout a gauche, +100 = tout a droite
        0.0f,                                                    // DEMARRAGE NEUTRE : au centre
        juce::AudioParameterFloatAttributes().withLabel ("%")));

    // --- CORRECTION BONUS : l'inversion de phase ---
    layout.add (std::make_unique<juce::AudioParameterBool> (
        juce::ParameterID { "phase", 1 },
        "Phase",
        false));                                                 // DEMARRAGE NEUTRE : pas inversee

    return layout;
}

GainProcessor::GainProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput  ("Entree", juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Sortie", juce::AudioChannelSet::stereo(), true)),
      parametres (*this, nullptr, "PARAMETRES", creeLesParametres())
{
}

// ---------------------------------------------------------------------
//  2) Avant de jouer : on prepare ce qui depend de la frequence
//     d'echantillonnage (44 100, 48 000 Hz...).
// ---------------------------------------------------------------------
void GainProcessor::prepareToPlay (double sampleRate, int /*samplesPerBlock*/)
{
    gainLisse.reset (sampleRate, 0.05);   // le volume met 50 ms pour glisser vers sa nouvelle valeur
    const float gainDb = parametres.getRawParameterValue ("gain")->load();
    gainLisse.setCurrentAndTargetValue (juce::Decibels::decibelsToGain (gainDb));

    panLisse.reset (sampleRate, 0.05);   // le pan glisse aussi, sinon clics
    panLisse.setCurrentAndTargetValue (parametres.getRawParameterValue ("pan")->load() / 100.0f);
}

// ---------------------------------------------------------------------
//  3) LE TRAITEMENT DU SON.
//     Un echantillon = un nombre entre -1 et +1 (la position de la
//     membrane du haut-parleur a un instant donne).
//     Changer le volume = multiplier chaque echantillon par un nombre.
//       x 1   -> rien ne change (0 dB)
//       x 2   -> environ +6 dB
//       x 0,5 -> environ -6 dB
// ---------------------------------------------------------------------
void GainProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals pasDeDenormaux;   // evite que le processeur rame sur des nombres minuscules

    // On lit le potard (en dB) et on le convertit en "multiplicateur".
    const float gainDb = parametres.getRawParameterValue ("gain")->load();
    gainLisse.setTargetValue (juce::Decibels::decibelsToGain (gainDb));

    // Le pan : de -100..+100 on passe a -1..+1
    panLisse.setTargetValue (parametres.getRawParameterValue ("pan")->load() / 100.0f);

    // La phase : x -1 si le bouton est enfonce, x 1 sinon
    const bool  phaseInversee = parametres.getRawParameterValue ("phase")->load() > 0.5f;
    const float signe         = phaseInversee ? -1.0f : 1.0f;

    const int nbCanaux      = buffer.getNumChannels();   // 2 en stereo : gauche et droite
    const int nbEchantillons = buffer.getNumSamples();   // par ex. 512

    // Pour chaque instant du bloc...
    for (int i = 0; i < nbEchantillons; ++i)
    {
        const float gain = gainLisse.getNextValue();     // le gain avance d'un petit pas
        const float pan  = panLisse.getNextValue();      // le pan aussi

        // Pan : vers la droite on baisse la gauche, vers la gauche on baisse la droite
        const float multGauche = (pan > 0.0f) ? 1.0f - pan : 1.0f;
        const float multDroite = (pan < 0.0f) ? 1.0f + pan : 1.0f;

        // ...et pour chaque canal (gauche, droite)...
        for (int canal = 0; canal < nbCanaux; ++canal)
        {
            const float multPan = (canal == 0) ? multGauche : multDroite;   // canal 0 = gauche, 1 = droite
            float* echantillons = buffer.getWritePointer (canal);
            echantillons[i] = echantillons[i] * gain * multPan * signe;
        }
    }
}

// ---------------------------------------------------------------------
//  4) Sauvegarde / rechargement des reglages avec le projet Ableton.
// ---------------------------------------------------------------------
void GainProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    if (auto xml = parametres.copyState().createXml())
        copyXmlToBinary (*xml, destData);
}

void GainProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (parametres.state.getType()))
            parametres.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessorEditor* GainProcessor::createEditor()
{
    return new GainEditor (*this);
}

// Point d'entree : c'est ici qu'Ableton "fabrique" le plugin.
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new GainProcessor();
}
