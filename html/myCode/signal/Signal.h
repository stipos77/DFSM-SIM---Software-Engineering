/*! \file */

#ifndef SIGNAL_H_
#define SIGNAL_H_


#include <random>
#include <vector>


const float HIGH_THRESH_VOLT = 3.3f;  /*!< Logiklevel-Schwellspannung */
const float DEADBAND_VOLT = 0.2f;  /*!< Totzone für Logiklevel-Wechsel */
const float HIGH_LEVEL_VOLT = 5.0f;  /*!< Nominalspannung für Logiklevel true
	(HIGH, 1) */
const float LOW_LEVEL_VOLT = 0.0f;  /*!< Nominalspannung für Logiklevel false
	(LOW, 0) */
const float NOISE_ABS_MAX_VOLT = 0.02f;  /*!< Maximalbetrag Rauschspannung */


//! Deklarationen im namespace signal
/*!
 * Stellt Funktionen, Typdefinitionen und Objekte (Zufallsgenerator)
 * zum Umgang mit Signalen bereit
 */
namespace sgnl
{
	typedef double Volt; /*!< Spannung / V */
	typedef int Nanoseconds; /*!< Zeit / Nanosekunden */

	extern std::random_device rd_; /*!< Seed für Zufallsgenerator */
	extern std::mt19937 gen_; /*!< Zufallsgenerator */
	extern std::uniform_int_distribution<> distr_; /*!< Intervall der
		Zufallswerte */

	//! Beaufschlagt den übergebenen Spannungswert mit einer Störung
    /*!
	 * \param a_voltage Spannungswert
	 * \return Gestörter Spannungswert
	 */
	Volt applyNoise(sgnl::Volt a_voltage);

	//! Beaufschlagt die übergebenen Spannungswerte mit einer Störung
    /*!
	 * \param a_voltages Spannungswerte
	 * \return Gestörte Spannungswerte
	 */
	std::vector<Volt> applyNoise(std::vector<sgnl::Volt> a_voltages);

	//! Gibt die den übergebenen Spannungswerten zuzuordnenden Logiklevels zurück
	/*!
	 * Es sind auch die Logiklevels des vorherigen Simulationsschritts zu
	 * übergeben, da im Fall einer Spannung innerhalb der Totzone kein Wechsel
	 * des vorherigen Logiklevels stattfinden soll (wichtig für
	 * Flankenerkennung bei verrauschtem Signal)
	 * \image html deadband.png
	 * \param a_voltages Spannungswerte im aktuellen Simulationsschritt
	 * \param a_prevLogicLevels Logiklevels im vorherigen Simulationsschritt
	 * \return Sich ergebende Logiklevels im aktuellen Simulationsschritt
	 */
	std::vector<bool> voltageToLogical(
		std::vector<sgnl::Volt> a_voltages,
		std::vector<bool> a_prevLogicLevels);

	//! Gibt die zugehörigen Nominalspannungswerte für die übergebenen Logiklevels zurück
	/*!
	 * Die Konvertierung ist true->HIGH_LEVEL_VOLT, false->LOW_LEVEL_VOLT
	 * \param a_logicLevels Logiklevels
	 * \return Zu den Logikleveln gehörige Nominalspannungswerte
	 */
	std::vector<Volt> logicalToVolt(std::vector<bool> a_logicLevels);

} // namespace sgnl


#endif /* SIGNAL_H_ */
