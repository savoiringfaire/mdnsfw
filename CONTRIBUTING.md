# Contributing to mdnsfw

Thank you for your interest in contributing to mdnsfw!

## Development Workflow

### Setting Up Your Development Environment

1. Fork the repository
2. Clone your fork:
   ```bash
   git clone https://github.com/YOUR_USERNAME/mdnsfw.git
   cd mdnsfw
   ```

3. Install dependencies (Ubuntu/Debian):
   ```bash
   sudo apt-get install autoconf automake build-essential
   ```

### Building from Source

```bash
./autogen.sh
./configure
make
```

### Running Tests

Always run tests before submitting a pull request:

```bash
make check
```

You can also run the full distribution check:

```bash
make distcheck
```

This ensures the project can be properly packaged and distributed.

### Code Style

- Use consistent indentation (tabs for indentation, spaces for alignment)
- Follow existing code style in the project
- Keep functions focused and reasonably sized
- Add comments for complex logic

### Writing Tests

When adding new functionality:

1. Add tests to the appropriate file in `tests/`
2. If creating new test files, update `tests/Makefile.am`
3. Ensure all tests pass with `make check`

Test files should:
- Be named `test_*.c`
- Print "PASS: test_name" for each successful test
- Use `assert()` for validation
- Return 0 on success, non-zero on failure

### Submitting Pull Requests

1. Create a new branch for your feature:
   ```bash
   git checkout -b feature/your-feature-name
   ```

2. Make your changes and commit them:
   ```bash
   git add .
   git commit -m "Add feature: description"
   ```

3. Push to your fork:
   ```bash
   git push origin feature/your-feature-name
   ```

4. Open a pull request on GitHub

### Pull Request Guidelines

- Ensure all CI checks pass
- Include tests for new functionality
- Update documentation if needed
- Keep commits focused and write clear commit messages
- Reference any related issues in the PR description

### CI/CD

The project uses GitHub Actions for continuous integration:

- **CI Workflow**: Runs on every push and pull request
  - Builds the project on multiple Ubuntu versions
  - Runs the test suite (`make check`)
  - Runs distribution checks (`make distcheck`)
  - Performs code quality checks with cppcheck

- **Release Workflow**: Runs when version tags are pushed
  - Creates GitHub releases automatically
  - Attaches distribution tarballs to releases

### Creating Releases

Releases are automated through GitHub Actions. To create a release:

1. Update version in `configure.ac` if needed
2. Create and push a version tag:
   ```bash
   git tag -a v0.2.0 -m "Release version 0.2.0"
   git push origin v0.2.0
   ```

The release workflow will automatically:
- Build the project
- Run tests
- Create a distribution tarball
- Create a GitHub release with release notes

## Questions?

If you have questions or need help, feel free to open an issue on GitHub.
