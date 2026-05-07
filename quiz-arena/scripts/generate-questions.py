#!/usr/bin/env python3
"""
Générateur de questions pour Quiz Arena
Usage: python generate-questions.py <catégorie> <nombre>
"""

import sys
import random

# Banque de questions par catégorie
QUESTIONS = {
    "general": [
        ("Quelle est la capitale de la France ?", "Paris", "1", "100", "Capitale depuis le 5ème siècle"),
        ("Combien font 2+2 ?", "4", "1", "50", "Mathématiques de base"),
        ("Qui a peint la Joconde ?", "Léonard de Vinci", "2", "150", "Peinte entre 1503 et 1519"),
        ("Quel est le plus grand océan du monde ?", "Pacifique", "2", "150", "165 millions de km²"),
        ("En quelle année a eu lieu la Révolution française ?", "1789", "3", "200", "Débutée le 14 juillet"),
        ("Quel est le symbole chimique de l'or ?", "Au", "3", "200", "Du latin 'aurum'"),
        ("Qui a écrit 'Les Misérables' ?", "Victor Hugo", "2", "150", "Publié en 1862"),
        ("Quelle est la vitesse de la lumière en m/s ?", "299792458", "4", "300", "Exactement 299 792 458 m/s"),
        ("Quel est le plus grand mammifère ?", "Baleine bleue", "2", "150", "Jusqu'à 30 mètres"),
        ("Quelle planète est la plus proche du Soleil ?", "Mercure", "2", "150", "58 millions de km"),
        ("Qui a inventé l'ampoule électrique ?", "Edison", "2", "150", "Thomas Edison en 1879"),
        ("Quel est le plus grand pays du monde ?", "Russie", "2", "150", "17 millions de km²"),
        ("Combien de continents y a-t-il ?", "7", "1", "100", "Asie, Afrique, Amérique du Nord, etc."),
        ("Quel est le plus long fleuve du monde ?", "Nil", "3", "200", "6 650 km"),
        ("Qui a découvert l'Amérique ?", "Christophe Colomb", "2", "150", "En 1492"),
        ("Quelle est la monnaie du Japon ?", "Yen", "2", "150", "¥"),
        ("Combien de joueurs dans une équipe de football ?", "11", "1", "100", "10 + gardien"),
        ("Quel est le plus haut sommet du monde ?", "Everest", "2", "150", "8 848 mètres"),
        ("Qui a composé la 9ème symphonie ?", "Beethoven", "3", "200", "Symphonie du 'Ode à la joie'"),
        ("Quelle est la langue la plus parlée au monde ?", "Mandarin", "3", "200", "Chinois mandarin"),
    ],
    "science": [
        ("Quelle est la formule de l'eau ?", "H2O", "1", "100", "Deux hydrogènes, un oxygène"),
        ("Qui a découvert la pénicilline ?", "Alexander Fleming", "3", "200", "Découverte en 1928"),
        ("Quel est l'organe le plus grand du corps humain ?", "Peau", "2", "150", "Environ 2 m²"),
        ("Quelle particule est chargée négativement ?", "Électron", "3", "200", "Découverte par J.J. Thomson"),
        ("Quel est le nombre de chromosomes humains ?", "46", "3", "200", "23 paires"),
        ("Quelle est la planète rouge ?", "Mars", "1", "100", "En raison de l'oxyde de fer"),
        ("Qui a proposé la théorie de la relativité ?", "Einstein", "3", "200", "1905 et 1915"),
        ("Quel est le plus petit os du corps ?", "Étrier", "4", "300", "Dans l'oreille moyenne"),
        ("Quelle est la vitesse du son dans l'air ?", "343", "4", "300", "En m/s à 20°C"),
        ("Quel élément a le numéro atomique 1 ?", "Hydrogène", "1", "100", "Le plus simple et abondant"),
        ("Quelle est la loi de Newton sur l'inertie ?", "Première", "3", "200", "Loi de l'inertie"),
        ("Quel gaz les plantes absorbent-elles ?", "CO2", "2", "150", "Dioxyde de carbone"),
        ("Quelle est la planète la plus grande ?", "Jupiter", "2", "150", "318 fois la Terre"),
        ("Quel est le pH neutre ?", "7", "2", "150", "À 25°C"),
        ("Quelle est la molécule de l'ADN ?", "Double hélice", "3", "200", "Structure découverte en 1953"),
        ("Quel est le plus grand organe interne ?", "Foie", "3", "200", "Environ 1,5 kg"),
        ("Quelle est la distance Terre-Lune ?", "384400", "4", "300", "En kilomètres"),
        ("Quel métal est liquide à température ambiante ?", "Mercure", "3", "200", "Hg, point de fusion -39°C"),
        ("Quelle est la vitesse de libération de la Terre ?", "11.2", "5", "400", "En km/s"),
        ("Quel est le nombre d'Avogadro ?", "6.022", "5", "400", "6,022 × 10^23 mol^-1"),
    ],
    "history": [
        ("Qui était le premier empereur romain ?", "Auguste", "3", "200", "Règne de 27 av. J.-C. à 14 ap. J.-C."),
        ("En quelle année a eu lieu la bataille de Waterloo ?", "1815", "3", "200", "18 juin 1815"),
        ("Qui a construit le mur de Chine ?", "Qin Shi Huang", "4", "300", "Premier empereur de Chine"),
        ("Quelle était la capitale de l'Empire aztèque ?", "Tenochtitlan", "4", "300", "Actuelle Mexico"),
        ("Qui a été le premier président des États-Unis ?", "George Washington", "2", "150", "De 1789 à 1797"),
        ("En quelle année a eu lieu la chute du mur de Berlin ?", "1989", "2", "150", "9 novembre 1989"),
        ("Qui a été le premier homme sur la Lune ?", "Neil Armstrong", "2", "150", "20 juillet 1969"),
        ("Quelle dynastie a construit la Grande Muraille ?", "Qin", "3", "200", "221-206 av. J.-C."),
        ("Qui était le 'Roi Soleil' ?", "Louis XIV", "2", "150", "Règne de 1643 à 1715"),
        ("En quelle année a eu lieu la Première Guerre mondiale ?", "1914", "2", "150", "Jusqu'en 1918"),
        ("Qui a fondé l'Empire mongol ?", "Gengis Khan", "3", "200", "Vers 1206"),
        ("Quelle était la capitale de l'Empire byzantin ?", "Constantinople", "3", "200", "Actuelle Istanbul"),
        ("Qui a inventé l'imprimerie ?", "Gutenberg", "3", "200", "Vers 1440"),
        ("En quelle année a eu lieu la Révolution russe ?", "1917", "3", "200", "Octobre 1917"),
        ("Qui était Cléopâtre ?", "Reine d'Égypte", "3", "200", "Dernière pharaonne"),
        ("Quelle était la route des épices ?", "Route commerciale", "4", "300", "Entre Asie et Europe"),
        ("Qui a découvert le Brésil ?", "Pedro Álvares Cabral", "4", "300", "En 1500"),
        ("Quelle était la première dynastie chinoise ?", "Xia", "5", "400", "Vers 2070 av. J.-C."),
        ("Qui a été le premier pharaon d'Égypte ?", "Narmer", "5", "400", "Vers 3150 av. J.-C."),
        ("En quelle année a eu lieu la bataille de Hastings ?", "1066", "4", "300", "14 octobre 1066"),
    ],
    "movies": [
        ("Qui a réalisé 'Pulp Fiction' ?", "Quentin Tarantino", "2", "150", "Sorti en 1994"),
        ("Quel film a remporté l'Oscar du meilleur film en 1994 ?", "Forrest Gump", "3", "200", "6 Oscars"),
        ("Qui joue Iron Man dans les films Marvel ?", "Robert Downey Jr", "2", "150", "Depuis 2008"),
        ("Quel est le film le plus rentable de l'histoire ?", "Avatar", "3", "200", "2,9 milliards de dollars"),
        ("Qui a réalisé 'Inception' ?", "Christopher Nolan", "2", "150", "Sorti en 2010"),
        ("Quel film a la réplique 'Je suis ton père' ?", "Star Wars V", "2", "150", "L'Empire contre-attaque"),
        ("Qui a joué le Joker dans 'The Dark Knight' ?", "Heath Ledger", "2", "150", "Oscar posthume"),
        ("Quel est le premier film de Pixar ?", "Toy Story", "2", "150", "Sorti en 1995"),
        ("Qui a réalisé 'Parasite' ?", "Bong Joon-ho", "3", "200", "Palme d'or 2019"),
        ("Quel film a remporté le plus d'Oscars ?", "Ben-Hur", "4", "300", "11 Oscars en 1959"),
        ("Qui joue Jack dans 'Titanic' ?", "Leonardo DiCaprio", "1", "100", "Avec Kate Winslet"),
        ("Quel est le film le plus long de l'histoire ?", "Logistics", "5", "400", "857 heures !"),
        ("Qui a réalisé 'Le Parrain' ?", "Francis Ford Coppola", "2", "150", "Sorti en 1972"),
        ("Quel film a la réplique 'Hasta la vista, baby' ?", "Terminator 2", "2", "150", "1991"),
        ("Qui a joué Forrest Gump ?", "Tom Hanks", "2", "150", "Oscar du meilleur acteur"),
        ("Quel est le premier film en couleur ?", "Le Magicien d'Oz", "3", "200", "1939"),
        ("Qui a réalisé 'Jurassic Park' ?", "Steven Spielberg", "2", "150", "Sorti en 1993"),
        ("Quel film a remporté la Palme d'or en 2023 ?", "Anatomie d'une chute", "4", "300", "De Justine Triet"),
        ("Qui joue Harry Potter ?", "Daniel Radcliffe", "1", "100", "8 films de 2001 à 2011"),
        ("Quel est le film d'animation le plus rentable ?", "Le Roi Lion", "3", "200", "1,6 milliard de dollars"),
    ],
}

def generate_file(category, count):
    """Génère un fichier de questions"""
    if category not in QUESTIONS:
        print(f"Catégorie '{category}' non trouvée.")
        print(f"Catégories disponibles: {', '.join(QUESTIONS.keys())}")
        sys.exit(1)
    
    questions = QUESTIONS[category]
    
    if count > len(questions):
        print(f"⚠️  Seulement {len(questions)} questions disponibles pour {category}")
        count = len(questions)
    
    # Mélanger et sélectionner
    selected = random.sample(questions, count)
    
    # Formater la sortie
    filename = f"assets/questions/{category}.txt"
    
    with open(filename, 'w', encoding='utf-8') as f:
        for q in selected:
            # Format: question|réponse|catégorie|difficulté|points|explication
            line = f"{q[0]}|{q[1]}|{category.capitalize()}|{q[2]}|{q[3]}|{q[4]}\n"
            f.write(line)
    
    print(f"✅ {count} questions générées dans {filename}")

def main():
    if len(sys.argv) < 2:
        print("Usage: python generate-questions.py <catégorie> [nombre]")
        print(f"Catégories: {', '.join(QUESTIONS.keys())}")
        sys.exit(1)
    
    category = sys.argv[1].lower()
    count = int(sys.argv[2]) if len(sys.argv) > 2 else 10
    
    generate_file(category, count)

if __name__ == "__main__":
    main()
