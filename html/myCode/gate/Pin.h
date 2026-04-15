/*! \file */

#ifndef PIN_H_
#define PIN_H_


#include <string>

//! Fasst einen Gateinput oder -output in Form von Gatename und Index (Nummer) zusammen
class Pin
{
public:
	//! Parameterloser Konstruktor
	/*!
	 * Dieser wird benötigt, um std::map::operator[] mit Pin als value-type
	 * verwendbar zu machen. Es wird ein leerer Pin erzeugt. Kann verwendet
	 * werden, um eine noch nicht vorhandene Verbindung anzuzeigen
	 */
	Pin();

	//! Konstruktor
	/*!
	 * Initialisiert den Pin mit dem übergebenen Gatenamen und dem Input-
	 * bzw. Output-Index (Nummer)
	 * \param a_gateName Name des Gates
	 * \param a_idx Index (Nummer) des Input oder Output
	 */
	Pin(std::string a_gateName, int a_idx);

	//! Gibt den Namen des Gates zurück
    /*!
	 * \return Name des Gates
	 */
	std::string gateName() const;

	//! Gibt den Index (Nummer) des Input oder Output zurück
    /*!
	 * \return Index (Nummer) des Input oder Output
	 */
	int idx() const;

	//! Gibt zurück, ob es sich um einen leeren Pin handelt
    /*!
	 * \return true, falls Pin leer, false sonst
	 */
	bool empty() const;

	//! Prüft den übergebenen Pin auf Gleichheit mit diesem
	/*! 
     * \param a_other Rechte Seite des Vergleichs a == b
     * \return true, falls Gatename und Index (Nummer) gleich, false sonst
	 */
	bool operator==(const Pin& a_other) const;

	//! Wird benötigt, um Pin als key-type einer std::map verwendbar zu machen
    /*!
     * Die Sortierung erfolgt erst alphabetisch nach Gatename, dann
	 * nach Index (Nummer)
     * \param a_other Rechte Seite des Vergleichs a < b
	 * \return true, falls dieser Pin "kleiner" als der übergebene ist, false sonst
	 */
	bool operator<(const Pin& a_other) const;

private:
	std::string gateName_; /*!< Name des Gates */
	int idx_; /*!< Index (Nummer) des Input oder Output */
    
};


#endif /* PIN_H_ */
