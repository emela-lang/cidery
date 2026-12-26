// Host functions of machine.emel on JS. They give the same texts as machine.c, so that a pipeline
// finds what it made on the other target.
import { createHash } from "node:crypto";
import { accessSync, closeSync, constants, openSync, readSync, realpathSync, statSync } from "node:fs";
import { machine, type } from "node:os";
import { resolve } from "node:path";

export const platform = () => `${type()} ${machine()}`;

export const directory = () => realpathSync(".");

export const find = (program, dir, path) => {
  const places = program.includes("/") ? [program] : path.split(":").map((place) => `${place || "."}/${program}`);
  for (const place of places) {
    const file = resolve(dir, place);
    try {
      accessSync(file, constants.X_OK);
      if (statSync(file).isFile()) return realpathSync(file);
    } catch {
      // Not here: look in the next place.
    }
  }
  return "";
};

export const stamp = (path) => {
  try {
    const { size, mtimeNs, ctimeNs } = statSync(path, { bigint: true });
    return `${size} ${mtimeNs} ${ctimeNs}`;
  } catch {
    return "";
  }
};

export const sha256 = (path) => {
  let file;
  try {
    file = openSync(path, "r");
    const hash = createHash("sha256");
    const buffer = Buffer.alloc(1 << 20);
    for (let read; (read = readSync(file, buffer)) > 0; ) hash.update(buffer.subarray(0, read));
    return hash.digest("hex");
  } catch {
    return "";
  } finally {
    if (file !== undefined) closeSync(file);
  }
};
