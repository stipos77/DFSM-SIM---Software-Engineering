/*! \file */

#ifndef BMPPLOT_H_
#define BMPPLOT_H_

#include "simplebmp/simplebmp.h"
#include "../signal/Signal.h"

#include <vector>
#include <string>
#include <utility>


//! Ermöglicht die Ausgabe von Simulationsergebnissen als Plot in einer Bitmap-Datei (.bmp)
class BMPPlot
{
public:
	//! Konstruktor
    /*!
     * Initialisiert ein Plot-Bitmap der Groesse 1280x800, lädt das 
     * Zeichensatz-Bitmap und plottet den übergebenen Titel
	 * \param a_title Plot-Titel
	 */
	BMPPlot(const std::string& a_title);

	//! Plottet das übergebene Signal unter das zuvor geplottete Signal
    /*!
	 * \param a_signalName Name des Signals
	 * \param a_signal Signal-Spannungswerte; Es wird davon ausgegangen, dass
	 * die Werte im 1-Nanosekunden-Raster vorliegen
	 */
	void add(
		const std::string& a_signalName,
		const std::vector<sgnl::Volt>& a_signal);

	//! Plottet die Skalenstriche auf der Zeitachse im angegebenen Abstand
    /*!
	 * \param a_spacing Abstand zwischen den Skalenstrichen
	 */
	void setTimeTicks(sgnl::Nanoseconds a_spacing);

	//! Speichert den Plot als Bitmap-Bild. Dateiname ist ein Zeitstempel
	/*!
     * \return true, falls das Bild erfolgreich gespeichert wurde, false sonst
	 */
	bool save() const;

private:
	//! Pixelkoordinaten
	struct Coordinate
	{
		int x_;  /*!< X-Koordinate */
		int y_;  /*!< Y-Koordinate */
	};

	//! Pixelfarbe
	struct Color
	{
		unsigned char r_;  	/*!< Rot-Anteil, 0-255 */
		unsigned char g_;	/*!< Gruen-Anteil, 0-255 */
		unsigned char b_;	/*!< Blau-Anteil, 0-255 */
	};

	//! Plottet die übergebenen Pixel
    /*!
	 * \param a_pixels Pixelkoordinaten
	 * \param a_color Pixelfarbe
	 */
	void plotPixels(
		const std::vector<Coordinate>& a_pixels,
		Color a_color);

	//! Plottet den übergebenen Text
    /*!
	 * \param a_where Koordinaten der oberen linken Ecke des ersten Zeichens
	 * \param a_text Zu plottender Text
	 */
	void plotText(Coordinate a_where, const std::string& a_text);

	//! Plottet den übergebenen Namen des Signals
    /*!
	 * \param a_signalName Name des Signals
	 */
	void plotSignalName(const std::string& a_signalName);

	//! Plottet die übergebenen Signal-Spannungswerte
    /*!
	 * \param a_values Signal-Spannungswerte
	 */
	void plotSignalValues(const std::vector<sgnl::Volt>& a_values);

	//! Plottet das t/U-Koordinatensystem für die übergebene Länge des Signals
    /*!
     * Ein Pixel entspricht einer Nanosekunde
	 * \param a_length Länge des Signals ( = Anzahl der Werte)
	 */
	void plotAxes(sgnl::Nanoseconds a_length);

	//! Gibt die Pixelkoordinaten einer Bresenham-Linie der Dicke 1 zwischen den übergebenen Start- und Endkoordinaten zurück
    /*!
	 * \param a_start Startkoordinaten der Linie
	 * \param a_end Endkoordinaten der Linie
	 * \return Alle Pixelkoordinaten der resultierenden Linie
	 */
	std::vector<BMPPlot::Coordinate> bresenhamLine(
		Coordinate a_start,
		Coordinate a_end) const;

	SimpleBMP plot_; /*!< Plot-Bitmap */
	SimpleBMP font_; /*!< Zeichensatz-Bitmap */
	int fontSizeX_;	/*!< Breite eines Zeichens */
	int fontSizeY_;	/*!< Höhe eines Zeichens */
	int nSignals_; /*!< Anzahl bisher geplotteter Signale */

};

#endif /* BMPPLOT_H_ */
