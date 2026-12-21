// Host functions of terminal.emel on JS.
import { isatty } from "node:tty";

export const isTerminal = (fd) => isatty(fd);
