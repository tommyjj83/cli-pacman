# cli-pacman

## Specification
The code in this repository implements a CLI variant of the Pac-Man game. The player, controlling our protagonist Pac-Man, will have the goal of collecting all the coins placed randomly across the map. Meanwhile, ghosts will make this task more difficult by moving around the map at different speeds and in different modes, such as chasing, fleeing, or being confused.

If Pac-Man and a ghost collide, the player loses one life, and Pac-Man respawns at a random location on the map. The ghosts can be made vulnerable for a limited time when Pac-Man picks up a special weapon. During this time, if Pac-Man meets a ghost, the ghost is eliminated.

The game provides occasional teleporters that appear on the map for a limited time and can be used by Pac-Man to teleport. As an extension, new types of bonuses may appear, such as a cherry that restores Pac-Man’s health.

The game will also be largely configurable through external files, allowing different settings to be loaded, maps to define the game layout, and the appearance of characters and objects to be customised.

## Example of an appearance and control

```
##########
#<   #  ;#
# ## #@  #
#   @    #
##########

Enter command: S

##########
#    #  ;#
#<## #   #
#! @  @  #
##########

Enter command: H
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

## Author
This project is created by Tomáš Jaroš, tomasek.jaros@seznam.cz, and @tommyjj83 on GitHub.

## Notes
This application was created as part of a semester project for the course BI-PA2 at FIT CTU.