#ifndef PERSISTANCE_XML_H
#define PERSISTANCE_XML_H

#include "persistance.h"

/*
 * Implementation XML de la persistance.
 *
 * Format (un element par ligne pour une analyse fiable) :
 *
 *   <cinematheque>
 *     <realisateurs>
 *       <realisateur id="r1" nom="..." prenom="..." naissance="JJ/MM/AAAA" nationalite="..."/>
 *     </realisateurs>
 *     <acteurs>
 *       <acteur id="a1" nom="..." prenom="..." naissance="JJ/MM/AAAA" nationalite="..."/>
 *     </acteurs>
 *     <films>
 *       <film titre="..." annee="1999" duree="135" genre="Action" realisateur="r1" acteurs="a1,a2,a3"/>
 *     </films>
 *     <cinemas>
 *       <cinema id="1" nom="..." adresse="..."/>
 *     </cinemas>
 *     <liaisons>
 *       <liaison de="1" vers="2" temps="12.5"/>
 *     </liaisons>
 *   </cinematheque>
 *
 * Les films referencent realisateurs et acteurs par identifiant : aucune
 * information de personne n'est dupliquee, conformement a la modelisation.
 */
Persistance *persistance_xml_creer(void);

#endif /* PERSISTANCE_XML_H */