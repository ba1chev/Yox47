import os
import signal
import subprocess
from pathlib import Path
from typing import BinaryIO
from time import monotonic
from tempfile import TemporaryFile

from command_result import CommandResult


# in bytes
MAX_OUTPUT_SIZE = 64 * 1024


# starts one command and waits for it, but not forever
class CommandRunner:
    def __init__(self, command: list[str], directory: Path, max_time: int) -> None:
        self.command = command
        self.directory = directory
        # in seconds
        self.max_time = max_time

    def run(self, input_file: Path) -> CommandResult:
        stop_reason = ""
        # files and not pipes, because a program can print more than the memory
        with open(input_file, "rb") as stdin, TemporaryFile() as stdout, TemporaryFile() as stderr:
            start = monotonic()
            # in a new session, so everything started by the command can be stopped
            process = subprocess.Popen(self.command, cwd=self.directory, stdin=stdin,
                stdout=stdout, stderr=stderr, start_new_session=True)
            try:
                process.wait(self.max_time)
            except subprocess.TimeoutExpired:
                os.killpg(process.pid, signal.SIGKILL)
                process.wait()
                stop_reason = f"The program was stopped after {self.max_time} seconds"
            time = round((monotonic() - start) * 1000)

            result = CommandResult(output=self.read_text(stdout), error=self.read_text(stderr),
                exit_code=process.returncode, time=time)

        # a negative number is the signal which stopped the command
        if process.returncode < 0:
            result.exit_code = None
            if stop_reason == "":
                stop_reason = self.get_signal_error(-process.returncode)
            result.error += stop_reason
        return result

    # only the start, because a program can print too much
    @staticmethod
    def read_text(file: BinaryIO) -> str:
        file.seek(0)
        text = file.read(MAX_OUTPUT_SIZE + 1)
        if len(text) > MAX_OUTPUT_SIZE:
            return (text[:MAX_OUTPUT_SIZE].decode("utf-8", "replace") +
                "\n[the output is too long]\n")
        return text.decode("utf-8", "replace")

    @staticmethod
    def get_signal_error(number: int) -> str:
        if number == signal.SIGXFSZ:
            return "The program was stopped because it writes too much"
        return f"The program was stopped by {signal.Signals(number).name}"
