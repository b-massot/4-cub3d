*This project has been created as part of the 42 curriculum by <bmassot>, <ajeanren>.*

# cub3D

Readme for cub3D project (42 rank 4), inspired by Wolfenstein-like raycasting.

## Description

`cub3D` renders a first-person view inside a maze using raycasting with MiniLibX.

Mandatory features implemented:
1. Parsing a `.cub` map file.
2. Different wall textures depending on wall orientation (N/S/W/E).
3. Floor and ceiling colors.
4. Runtime controls: `W`, `A`, `S`, `D`, `LEFT`, `RIGHT`, `ESC`.
5. Clean close on window cross.
6. Error handling with `Error` + message.

## Repository Structure

Main implementation is in:
1. `src/`

Other folders:
1. `adri/` contains earlier or alternative implementation/testing assets.
2. `libft/` local libft dependency.
3. `minilibx-linux/` local MiniLibX dependency.

## Instructions

From project root:

```bash
cd src
make
./cub3D maps/good/subject_map.cub
```

Available Makefile rules in `src/Makefile`:
1. `all`
2. `clean`
3. `fclean`
4. `re`
5. `bonus`

### Build and Run

Quick run example:

```bash
cd src
make
./cub3D maps/good/matrix.cub
```

## Controls

1. `W` / `S`: move forward / backward
2. `A` / `D`: strafe left / right
3. `LEFT` / `RIGHT`: rotate camera
4. `ESC`: quit cleanly
5. Window red cross: quit cleanly

## Map Format (`.cub`)

Expected identifiers:
1. `NO`, `SO`, `WE`, `EA` texture paths
2. `F` floor color (`R,G,B`)
3. `C` ceiling color (`R,G,B`)

Validation rules implemented:
1. File extension must be `.cub`.
2. Texture paths must be valid `.xpm` files.
3. RGB format must be valid and within `0..255`.
4. Exactly one player spawn (`N`, `S`, `W`, or `E`).
5. Map must be enclosed (flood-fill wall validation).

## Subject Compliance Notes (Mandatory)

Checked against `en.subject.pdf`:
1. Smooth window handling is respected (focus changes/minimize behavior delegated to MLX loop handling).
2. ESC and red cross close cleanly.
3. Required movement and camera rotation keys are implemented.
4. Wall orientation textures and floor/ceiling colors are rendered.

Note:
1. Dynamic window resize is not a mandatory requirement in subject wording.

## Error Handling

On invalid input/map, program returns non-zero and prints to stderr:

```text
Error
<message>
```

Examples:
1. `Invalid or missing texture path`
2. `Invalid RGB color format`
3. `Invalid map configuration`

## Testing

Examples of useful manual tests:

```bash
cd src
./cub3D maps/good/matrix.cub
./cub3D maps/bad/textures_not_xpm.cub
```

Leak check example:

```bash
cd src
valgrind --leak-check=full --show-leak-kinds=all ./cub3D maps/good/matrix.cub
```

## Resources

References used for cub3D project.

### Web resources
1. [Introduction to cub3d](https://ibon-ira-cub3d.mintlify.app/introduction)
2. [DeepWiki mcombeau/cub3D](https://deepwiki.com/mcombeau/cub3D/5.2-map-validation)

### Videos

To complete.

### Art and other
1. [Texturize](https://texturize.app/generators)
2. [Makefile cheat sheet](https://gist.github.com/evertrol/4b6fd05f3b6be2b331c60638b1af7101)

### AI usage

AI was used as support for:
1. Documentation drafting and cleanup.
2. Review checklists against subject requirements.
3. Editing this Readme file.

All generated content was reviewed and validated against project code and subject constraints.

## Special thanks

Thanks to peers and evaluators for testing and feedback.