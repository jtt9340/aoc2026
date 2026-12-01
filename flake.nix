{
  description = "Advent of Code 2026";

  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs?ref=nixos-unstable";
  };

  outputs = { nixpkgs, ... }: {
    devShells = builtins.mapAttrs (system: pkgs: {
      default = pkgs.mkShell {
        packages = with pkgs; [
          meson
          ninja
        ];
      };
    }) nixpkgs.legacyPackages;
  };
}
