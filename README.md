# PacMan

## Zadani z progtestu

Implementujte hru Pacman. Hlavní postava Pacman se snaží sesbírat všechny mince na herním plánu. Během toho se musí vyhýbat všem duchům, kteří se mu v tomto snaží zabránit. Pokud se hráči podaří sesbírat všechny mince, postupuje na další úroveň (jiný herní plán a/nebo obtížnost).

Hra musí splňovat následující funkcionality:

Hra musí dodržovat základní pravidla (př. nelze vykročit z mapy, …).

Implementujte alespoň následující herní mechaniky:

mince (zvýší skóre),

třešně (umožní lovit duchy),

teleporty (umožní hráči se teleportovat z jednoho místa na jiné).

Implementujte alespoň 3 různé druhy chování duchů (umělé inteligence). Druh chování musí jít nastavit pro každého ducha zvlášť.

Stav hry musí být znázorněn vizuálně (př. pokud duchové jsou zranitelní, jsou reprezentováni jiným znakem nebo jsou jinak vykreslení, …).

Hra musí být konfigurovatelná ze souboru:

lze načítat mapy (př. bludiště, startovní pozice duchů, druhy chování duchů, pozice bonusů, …)

definice obtížnosti (př. rychlost duchů, délka jednotlivých módů hry jako je lov duchů, pravděpodobnost na bonusy, …)

Hra umožňuje zobrazovat tabulku nejlepších hráčů.

Kde lze využít polymorfismus? (doporučené)

druhy chování duchů: pronásledování, prchání, predikce pohybu, hlídkování v sektoru, …

efekty bonusů: mince (body), třešnička (změna módu), srdíčko (život navíc), teleport (přemístění hráče), …

mód hry: standardní (duchové chodí dle svých běžných strategií), zběsilý (duchové pronásledují hráče), nezranitelný (duchové jsou pomalejší, dají se zabít), …

rozdělení postav na hracím plánu: hráč, duch

uživatelské rozhraní: konzole, ncurses, SDL, OpenGL (různé varianty), …

## Specifikace

Budu implementovat variantu hry PacMan. Hráč hrající za našeho protagonistu, Pacmana, bude mít za úkol postupně pozbírat
všechny mince, které se nachází na mapě. Při tom mu budou postup ztěžovat duchové, kteří se budou pohybovat po mapě, a
to v různých rychlostech či módech, jako nahánění, úprk nebo pomatení. Pokud se Pacman a duch potkají, hráč ztrácí jeden
život a spawnuje se náhodně na mapě. Duchy lze na určitý čas udělat zranitelnými sebráním zbraně. Pokud se v tuto chvíli
duch a PacMan potkají, duch umírá. Další možností jsou občasné teleporty, které se na určitou dobu mohou objevit na mapě
a mohou být využity PacManem pro teleportaci. Jako rozšíření se mohou objevit nové typy bonusů, jako například třešeň,
která pacmanovi doplní životy. Hra je také z velké části konfigurovatelná ze souborů, lze načítat různá nastavení, mapou
vytvořit hru samotnou, nebo měnit vzhled postav a objektů.

## Ukázka vzhledu a ovládání

```
##########
#<   #  ;#
# ## #@  #
#   @    #
##########

Zadej své další příkazy: S

##########
#    #  ;#
#<## #   #
#! @  @  #
##########

Zadej své další příkazy: H
Help:
    n   new game
    c   commands
    q   quit

##########
#    #  ;#
# ## #@  #
#<@      #
##########
.
.
.
```

## Polymorfismus

Polymorfismu bude využito například u duchů, u kterých se nastavuje pohybový mód pro jednotlivé fáze, ve kterých se mohou
nacházet. Poté pří volání metody get_next_position, která se bude dotazovat některé z tříd děděných z CMove, se bude duch
pohybovat podle zadané strategie.

Polymorfismu je taktéž využito u nepohyblivých předmětů, tedy například mince či teleportu. Zde se uplatňuje při
volání funkce pick, která zařídí různé chování v závislosti na tom, o jaký objekt se jedná.

Polymorfní je i volání metody print, kde každý objekt se umí vypsat a objeví se tak na mapě.