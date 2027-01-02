# Age of Legends

A free fan game for the Game Boy Advance by **jevansman**: Kanto, Johto, Hoenn and Sinnoh in one story.

- Play it, read the guide or give feedback: https://age-of-legends.github.io
- Found a bug? [Open an issue](../../issues).

This is the full source. Take it apart, learn from it, or build your own game on top of it.

## Building

1. Set up the tools with [INSTALL.md](INSTALL.md). Where it says to clone `pokeemerald-expansion`, clone this repository instead.
2. Run `make` (add `-j4` or so to go faster).
3. You get `pokeemerald.gba`.

Version 2.1.0 builds to SHA-1 `8a9ce56739aa1309638103a458132ae93b0db7c4` with devkitARM or arm-none-eabi-gcc of the same version it was made with. A different compiler version gives a working game with a different hash.

## Where things are

| What | Where |
|---|---|
| Maps, events and their scripts | `data/maps/` (open the project in [Porymap](https://github.com/huderlem/porymap)) |
| Story scenes that span maps | `data/scripts/age_of_legends_*.inc` |
| Trainer teams | `src/data/trainers.party`, `trainers_frlg.party`, `trainers_johto.party`, `battle_partners.party` |
| Wild Pokémon | `src/data/wild_encounters.json` |
| Pokémon stats, moves, evolutions | `src/data/pokemon/` |
| The intro and credits player | `src/aol_movie.c`, `data/aol_movie/` |
| Settings | `include/config/` |

The engine is documented in [`docs/`](docs/README-pokeemerald-expansion.md).

## Using it in your own game

Please do. These are the rules:

- **Credit jevansman** and Age of Legends.
- **Keep the credits below.** Several of these artists and musicians share their work only if they are named, and their rules still apply to their work.
- **Ask Othienka before you reuse the armoured Mewtwo sprites.** They ask people to do that.
- **Keep it free.** Nothing here can be sold.
- **Share a patch, never a ROM.**

The parts made for Age of Legends (its story, scripts, maps and code) are free for non-commercial fan games on those terms. Everything else belongs to the people listed here, and Pokémon belongs to Nintendo, Creatures Inc. and GAME FREAK inc. This project is not made or endorsed by them.

## Credits

- **A ROM hack by:** jevansman (Story, world, design and direction)
- **Game engine:** pokeemerald, by pret
- **Base and battle engine:** pokeemerald-expansion 1.17.0, by ROM Hacking Hideout (Contributors: AgustinGDLV, Alex, Bassoonian, DizzyEggg, ghoulslash, hedara90, Martin Griffin, Pawkkie, Philipp AUER, tertu, psf, wiz1989, PCG, kittenchilly, ExpoSeed, Linathan, Eduardo Quezada, khbsd, Cafe, agsmgmaster64, Ruby, mudskipper13, surskitty, grintoul, bassforte123, iriv24, Bivurnum, Emilia Daelman, RavePossum, Zatsu, poetahto, lordraindance2, Pablo Pena, tustin2121, Phantonomy, Enrico Drago, Pyredrid, mv, Avara, Doesnty, FosterProgramming, Squeetz, ghostyboyy97, Marky, MandL27, cawtds, Frank DeBlasio, leo60228, shachar700, Eva, amiosi, mrdollsteak, TheXaman, ZnogyroP, luckytyphlosion, Josh, Gamer2020, SonikkuA-DatH, Jaizu, Miriam, Skeli, Josh Hufford, Kasenn, SabataLunar, PacFire, ChrispyChris27, LogicalLlama, KnightGallade, luuma, Emma, gammel2013, blusunrize, jtebbe, Liam, Gastly92, Montblanc, Black-Fragrant)
- **The Sinnoh region:** Sinnoh pokeemerald-expansion, by Lider Morti (Base graphics: Hoenn FR Style by Jaizu; snow tiles from the WhackaHack forum; other tiles from Sinnoh Legacy)
- **The Johto region:** Pokémon Heart & Soul (Lead developer Lil Dill. Team: TixoRebel, InfiniteBacon42, Exclsior, Phantonomy, DaniRainbow, Jozuno, leob0505. Engine: Modern Emerald by Resetes12. Sprites: Cesare_CBass, AveonTrainer, PurpleZaffre, BatimaTheBat, ShinyDragonHunter. Tilesets: Kertra (Crystal Advance), Ekat99, TheDeadHeroAlistair, Johto Redrawn Team. Maps: Kertra (Crystal Advance), blackfragrant (Fire Gold), SkidMarc25. Crystal Legacy: TSP (TheSmithPlays). Surfing Pokémon sprites: slawter666, wally-217)
- **Ash Ketchum sprites:** Alan Flygon (Ash in pyjamas: pkmntrainerrick)
- **Jessie and James:** Ody-chan (overworld), kimba616 (battle)
- **Max and Paul sprites:** Zender1752 (Tobias: epaulm (battle), vitorluiscolnago (overworld))
- **HGSS sprite rips:** MufasaKong (Trainers), Dragoon (overworlds, The Spriters Resource) (Gold's back sprite: Tsuka and Ozander)
- **Armoured Mewtwo:** Othienka (Battle and map sprites)
- **Title screen art:** "Mewtwo Vs Arceus" by KD-LoseAider
- **Spear Pillar tiles:** Pokémon Gaia Tileset11, by zetavares852
- **Theme music:** "Pokémon Theme on Guitar", performed by Niall Stenson ("Pokémon Theme" written by Tamara Loeffler and John Siegler)
- **Sinnoh music:** Exabyte U ("[Pokemon DPPt] Midi & Soundfont", ripped and sorted)
- **Giovanni's theme:** ShinkoNetCavy ("Battle! VS Team Rainbow Rocket" (MIDI))
- **Johto music:** CyanSMP64 (NDS Music Expansion, via Pokémon Heart & Soul)
- **Data and reference:** pokefirered and pokeplatinum by pret, PokéAPI
- **Special thanks:** Lider Morti, The Heart & Soul team, RHH and pret, Every artist and musician named here
- **Pokémon:** is owned by Nintendo, Creatures Inc. and GAME FREAK inc. (Age of Legends is a free fan game, not made or endorsed by them)

The pokeemerald-expansion contributor list is in [docs/CREDITS-pokeemerald-expansion.md](docs/CREDITS-pokeemerald-expansion.md).
