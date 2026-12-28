# AEGIS — Rétro-ingénierie du sceau : formules et état

*Note technique pour recoder le `sealer` en C. Chaque point indique son **niveau de preuve**.*

Binaire : `ministry`, **Rust**, x86-64, strippé, **anti-debug** (lit `TracerPid` via `/proc/self/status` → `gdb`/`strace` détectés). Conséquence : **analyse statique uniquement** (Ghidra/radare2/objdump), pas de debug dynamique.

---

## 0. Le secret (confirmé)

Des indices sont cachés dans le binaire, **XOR avec la clé `Aegis1984`** (keystream = `offset % 9`). Décodés, ce sont 4 **notes de terrain W.A.S.H.** :

| Note | Texte | Traduction en règle |
|---|---|---|
| 0 | *The lower half shows you the way.* | tout se calcule sur la **moitié basse** de l'image |
| 1 | *Fire moves it across, the sea lifts it up.* | **rouge → x** (horizontal), **bleu → y** (vertical) |
| 2 | *Use the answer and circles.* | **42** et **modulo** (`% 42`) |
| 3 | *The grey chooses the words.* | le **niveau de gris** choisit la **phrase** |

Script de décodage fourni : `wash_notes_decode.py`.

---

## 1. Comportement du sceau (confirmé, mesuré)

- **Déterministe** : sceller deux fois donne un résultat identique.
- Le sceau est **du texte** écrit en luminance : `scellée = propre + s(x,y)` où `s` est ajouté **identiquement sur R, G, B** (amplitude max ±12). Les écarts par canal observés viennent seulement du **clipping** à 0/255.
- Le texte **dépend de l'image** (phrase + position). Coller le sceau d'une autre image → refusé.
- Taille du texte **proportionnelle à l'image** : hauteur de texte ≈ **0,174 × H** (ex. H=384 → ~67 px ; H=512 → ~89 px).

---

## 2. Choix de la phrase — CRACKÉ (empirique, forte preuve)

**Le gris de la moitié basse de l'image choisit la phrase** (Notes 0 + 3), par bandes croissantes :

| Gris moyen (moitié basse) | Phrase |
|---|---|
| sombre (≲ 80) | `42 is the answer` |
| ~80 – 130 | `On dit chocolatine` |
| ~130 – 170 | `Fondue > Raclette` |
| clair (≳ 170) | `Vive le WASH` |

> Pool connu = 4 phrases (thème résistance/memes). Il peut en exister d'autres non échantillonnées ; `% 42` (Note 2) suggère jusqu'à 42 entrées possibles. **Les seuils exacts et le pool complet restent à confirmer dans le code** (les phrases ne sont stockées ni en clair ni sous XOR simple → générées/assemblées à l'exécution).

---

## 3. Position verticale (y) — CRACKÉE en structure (corr 0,97)

`y` dépend du **bleu moyen de la moitié basse**, en **modulo 42**, étalé sur l'espace vertical libre :

```
y ≈ ( floor(bleu_moyen_moitié_basse) % 42 ) / 42 × (H − hauteur_texte)
```

- Corrélation `y0` ↔ `bleu_moitié_basse % 42` : **0,97**.
- Valide les Notes 0 (moitié basse) + 1 (la « mer » soulève = bleu→vertical) + 2 (modulo 42).
- **Pas encore pixel-exact** : l'écart vient de l'arithmétique entière exacte et de l'offset entre « haut de la boîte de texte » et « premier pixel encré » (dépend des glyphes). À figer depuis le code.

---

## 4. Position horizontale (x) — NON RÉSOLUE

La Note 1 dit **rouge → x**, mais aucune statistique simple du rouge (moyenne/somme, pleine image/moitié basse, `% 42`) ne corrèle (|corr| ≤ 0,32). Pas d'enroulement horizontal (0/160). 

Hypothèses à trancher **dans le code** : rouge sur une sous-région précise, interaction avec la largeur du texte (centrage), ou arithmétique entière spécifique. C'est le point principal qui reste.

---

## 5. Ce que le vérificateur exige (confirmé) — et pourquoi c'est jouable

`verify` recalcule l'attendu à partir de l'original et compare :

- **Hors de la zone du sceau** : l'image doit être **strictement identique** à l'originale (1 pixel de différence → INVALID).
- **Dans la zone** : lecture **robuste** (amplitude ×0,5–2, bruit ±8, jusqu'à 40 % de pixels effacés → toujours VALID).

**Donc ton sealer n'a pas besoin de pixels exacts** : il faut la **bonne phrase**, à la **bonne position/taille**, sans toucher au reste.

---

## 6. Boucle de développement (recommandée)

Tu ne peux pas sceller les 40 images protégées, mais tu as les sceaux exacts des **160 publiques**. Donc :

1. Réimplémente l'algo en C.
2. Compare ta sortie à celle du Ministère sur les **160 publiques** (via `verify`, ou pixel à pixel).
3. Quand ça matche partout, ça marchera sur les 40 protégées (même algo).

---

## 7. Ce qui reste à faire (en statique)

| Élément | État | Où finir |
|---|---|---|
| Phrase ← gris moitié basse | structure OK | seuils + pool complet dans le code |
| y ← bleu moitié basse % 42 | corr 0,97 | constantes entières + offset boîte/encre |
| x ← rouge | **non résolu** | fonction de scellement (désassemblage) |
| Police bitmap + amplitude | à extraire | données `.rodata` + rendu dans le code |

**Piste pour finir** : ouvrir `ministry` dans **Ghidra** (statique → l'anti-debug ne se déclenche pas), repérer la fonction de scellement (références aux dimensions image, aux constantes **42 = 0x2a** et aux opérations de division/modulo), et lire les 4 formules directement.
