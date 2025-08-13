#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <limits>
#include <ratio>

namespace constants
{
    /* Archimedes' constant pi */
    inline constexpr double pi { 3.1415926535897932 };//................... ""
    /* Euler's number */
    inline constexpr double e { 2.7182818284590452 };//.................... ""

    // General Physics.
    /* Planck's Constant */
    inline constexpr double h { 6.626070040e-34 };//....................... "J·s"
    /* Speed of Light in Vacuum */
    inline constexpr double c { 299792458 };//............................. "m/s"
    /* Standard Gravity */
    inline constexpr double g {9.80665};//................................. "m/s²"

    // Electromagnetic.
    /* Coulomb's Constant */
    inline constexpr double C { 8.987742438e9 };//......................... "N·m²/C²"

    // Atomic & Nuclear.
    /* Bohr Radius */
    inline constexpr double a0 { 0.52917721067e-10 };//.................... "m"
    /* Hartree Energy */
    inline constexpr double Eh { 4.359744650e-18 };//...................... "J"
    /* Hartree Energy in eV */
    inline constexpr double Eh_ev { 27.21138602 };//....................... "eV"
    /* Rydberg Constant */
    inline constexpr double rydberg { 10973731.568508 };//................. "1/m"

    // Physico-chemical.
    /* Avogadro's Number */
    inline constexpr double avogadro { 6.0221413e23 };//................... "1/mol"
    /* Atomic Mass Unit */
    inline constexpr double atomicMass { 1.660539040e-27 };//.............. "kg"
    /* Boltzmann Constant */
    inline constexpr double kB { 1.38064852e-23 };//....................... "J/K"
    /* Boltzmann Constant in eV */
    inline constexpr double kB_eV { 8.617333262145e-5 };//................. "eV/K"
    /* Boltzmann Constant in cal*/
    inline constexpr double kB_cal { 3.297623483e-24 };//.................. "cal/K"
    /* Boltzmann Constant in J/mol*/
    inline constexpr double kB_Jmol { 8.31446261815324 };//................ "J/(K⋅mol)"
    /* Boltzmann Constant in cal/mol*/
    inline constexpr double kB_calmol { 1.98720425864083 };//.............. "cal/(K⋅mol)"
    /* Boltzmann Constant in kJ/mol*/
    inline constexpr double kB_kJmol { 8.31446261815324e-3 };//............ "kJ/(K⋅mol)"
    /* Boltzmann Constant in kcal/mol*/
    inline constexpr double kB_kcalmol { 1.98720425864083e-3 };//.......... "kcal/(K⋅mol)"
    /* Gas Constante Joule */
    inline constexpr double R { 8.31446261815324 };//...................... "J⋅K−1⋅mol−1"
    /* Electron-volt */
    inline constexpr double eV { 1.6021766208e-19 };//..................... "J"
    /* Faraday Constant */
    inline constexpr double F { 96485.33289 };//........................... "C/mol"

    //Conversions
    /* rad to Degree */
    inline constexpr double rad2Deg { 180/constants::pi };//............... "Degree"


    //Others
    /* Not A Number */
    inline constexpr double nan
    { std::numeric_limits<double>::signaling_NaN() };//.................... "nan"
    /* Infinity (OverFlow) */
    inline constexpr double infinity
    { std::numeric_limits<double>::infinity() };//......................... "infinity"

    /* maximum difference between exp(a) + exp(b) -> if (a-b) > maxExpDiff return (a > b) : a ? b */
    inline constexpr double maxExpDiff { 50.0 };//......................... "double"
    /* log(0) = log(minLog) */
    inline constexpr double minLog { -1e9 };//............................ "double"
    //Others
    /* femto */
    inline constexpr std::ratio<1,1000000000000000> femto  ;//. "10^-15"
    /* pico */
    inline constexpr std::ratio<1,1000000000000> pico;//.... "10^-12"
    /* angstrom */
    inline constexpr std::ratio<1,10000000000> angstrom;//...... "10^-9"
    /* nano */
    inline constexpr std::ratio<1,1000000000> nano;//....... "10^-9"
    /* micro */
    inline constexpr std::ratio<1,1000000> micro;//.......... "10^-6"
    /* milli */
    inline constexpr std::ratio<1,1000> milli;//............. "10^-3"
    /* centi */
    inline constexpr std::ratio<1,100> centi;//.............. "10^-2"

    /* kilo */
    inline constexpr std::ratio<1000,1> kilo;//............. "10^3"
    /* mega */
    inline constexpr std::ratio<1000000,1> mega;//.......... "10^6"
    /* giga */
    inline constexpr std::ratio<1000000000,1> giga;//....... "10^9"
}


#endif // CONSTANTS_H
