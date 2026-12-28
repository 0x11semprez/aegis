# AEGIS — Comment on a trouvé le secret

---

## Le défi en une minute

Un « Ministère » (fictif) tamponne chaque image avec une marque **invisible**, comme un cachet secret. Son programme sait tamponner les images ordinaires, mais il **refuse** de tamponner 40 images « protégées ».

Notre mission : comprendre **comment** ce cachet invisible est fabriqué, pour pouvoir le reproduire nous-mêmes. Le « secret », c'est la **règle cachée** qui fabrique le cachet — une règle que le programme garde soigneusement dissimulée.

Ce document raconte, étape par étape et sans jargon, comment on l'a mise au jour.

---

## L'idée clé : un sceau invisible, c'est du texte caché

Le cachet modifie l'image **si légèrement** que l'œil ne voit rien. Mais une image est faite de millions de petits points colorés (les **pixels**) ; si on **exagère** la minuscule différence entre l'image d'origine et l'image tamponnée, le cachet apparaît.

Et là, surprise : c'est tout simplement **du texte** écrit en très pâle sur l'image. Par exemple « 42 is the answer » sur une photo d'immeubles, ou « On dit chocolatine » sur une photo de chat.

Donc « trouver le secret » revient à répondre à une question simple : **quelle règle le programme suit-il pour choisir ce texte et l'écrire ?**

---

## Étape 1 — Faire parler le programme

Avant de deviner, on **utilise** le programme normalement et on observe ses réactions.

Il comprend trois commandes :

- `seal` (tamponner) : prend une image propre et en sort une version tamponnée.
- `verify` (vérifier) : compare une image candidate à l'originale et répond **VALID** ou **INVALID**.
- `check` (contrôler) : vérifie les 40 images protégées d'un coup.

Premier test : on lui demande de tamponner les 200 images une par une. Résultat : **160 acceptées**, **40 refusées** (exactement les « protégées »). On confirme ainsi le terrain de jeu sans rien deviner.

> ℹ️ Leçon : on commence toujours par se servir de l'outil et noter précisément ce qu'il accepte, ce qu'il refuse, et ce qu'il répond.

---

## Étape 2 — Comparer l'avant et l'après

On tamponne une image ordinaire, puis on la compare **point par point** à l'originale. Trois constats :

1. **Peu de pixels changent**, et très peu (une différence de couleur minuscule), dans une **petite zone** seulement.
2. En **amplifiant** cette différence (environ ×15), le changement devient lisible : **c'est du texte**.
3. En tamponnant **deux fois** la même image, on obtient exactement le même résultat : le procédé est **déterministe** (pas de hasard). Et le texte **change d'une image à l'autre**.

> ℹ️ Leçon : « comparer l'original et le résultat » est la façon la plus simple de rendre visible un traitement invisible.

---

## Étape 3 — Tester ce que le vérificateur accepte

On « titille » la commande `verify` pour comprendre ses règles du jeu :

| Ce qu'on modifie sur l'image tamponnée | Réponse |
|---|---|
| 1 seul pixel **en dehors** de la zone du cachet | **INVALID** |
| 1 pixel **dans** la zone du cachet | VALID |
| On affaiblit ou renforce le cachet (×0,5 à ×2) | VALID |
| On ajoute du « bruit » (±8) sur tout le cachet | VALID |
| On efface jusqu'à **40 %** des pixels du cachet | VALID |

Conclusion en une phrase : le vérificateur exige que **tout le reste de l'image soit intact**, et il lit dans la zone du cachet un **message robuste** (qui résiste aux petites altérations).

> ℹ️ Leçon : connaître les règles du vérificateur dit exactement ce qu'une copie doit respecter — ici, ne pas toucher au reste de l'image, et écrire le bon message au bon endroit.

---

## Étape 4 — Le vrai secret : des messages cachés dans le programme

Un programme est un gros fichier d'instructions. On peut y chercher les textes lisibles qu'il contient (commande `strings`). Mais ici, les phrases du cachet **n'apparaissent nulle part** : elles sont **brouillées** exprès.

La technique de brouillage repérée s'appelle le **XOR**. Image mentale : un cadenas réversible. On passe le texte à travers un « mot de passe » pour le rendre illisible ; on repasse **le même mot de passe** pour le rendre à nouveau lisible. Le mot de passe trouvé dans le programme est : **`Aegis1984`**.

En « dé-brouillant » le programme avec ce mot de passe, des messages cachés apparaissent : les **notes de terrain W.A.S.H.** (W.A.S.H. est le groupe de résistants de l'histoire). **Ce sont les indices que les auteurs ont volontairement planqués** pour qui sait les déchiffrer.

> ⚠️ C'est **ça**, le secret resté introuvable pendant une heure : les indices étaient bien là, mais **brouillés par XOR avec `Aegis1984`**, donc invisibles aux recherches classiques.

---

## Ce que les messages cachés nous apprennent

Les quatre notes décrivent, de façon imagée, la recette du cachet :

- **Note 0 — « The lower half shows you the way. »** → ne pas regarder l'image en entier : la réponse se cache dans sa **moitié basse** (ou dans les détails fins).
- **Note 1 — « Fire moves it across, the sea lifts it up. »** → la **position** du texte vient des couleurs : le **rouge** (feu) décide du placement **horizontal**, le **bleu** (mer) du placement **vertical**.
- **Note 2 — « Use the answer and circles. »** → le calcul utilise le nombre **42** (« the answer ») et une arithmétique **circulaire** (le « modulo », c'est-à-dire « le reste d'une division »).
- **Note 3 — « The grey chooses the words. »** → c'est le **niveau de gris** (la luminosité) de l'image qui **choisit la phrase** à écrire.

Autrement dit : la luminosité choisit **quoi** écrire, et les canaux rouge/bleu décident **où** l'écrire.

---

## Résumé en 6 étapes (pour tout refaire soi-même)

1. **Lancer** le programme et noter ses commandes et ses réponses (quoi accepté, quoi refusé).
2. **Tamponner** une image, puis la **comparer** à l'originale et **amplifier** la différence → on voit le texte.
3. Vérifier que le procédé est **déterministe** et que le texte **dépend de l'image**.
4. **Sonder le vérificateur** pour connaître ses règles (reste de l'image intact + message robuste dans la zone).
5. Chercher les textes du programme ; constater qu'ils sont **brouillés**, puis les **dé-brouiller par XOR** avec le mot de passe `Aegis1984`.
6. **Lire les notes cachées** : elles donnent la recette (gris → phrase ; rouge → x, bleu → y ; 42 et modulo ; moitié basse).

> ✅ Le secret n'était pas une clé magique isolée, mais une **piste d'indices cachés par XOR** dans le programme. Une fois le mot de passe `Aegis1984` trouvé, tout le reste se déroule.
