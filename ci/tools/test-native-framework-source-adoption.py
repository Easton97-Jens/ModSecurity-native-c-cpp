#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Offline regressions for the separately configured native Framework source."""
from pathlib import Path
import json
import runpy
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[2]
SYNC = runpy.run_path(str(ROOT / "ci/tools/sync-framework-component-versions.py"))
OLD = "Easton97-Jens/ModSecurity-test-Framework"
NEW = "Easton97-Jens/ModSecurity-native-test-framework"
CURRENT_SHA = json.loads((ROOT / "ci/tooling/project-versions.lock.json").read_text())["framework_sha"]
NEXT_SHA = "f" * 40 if CURRENT_SHA != "f" * 40 else "e" * 40
PATH = ".github/workflows/test-nginx.yml"
SPEC = next(item for item in SYNC["FRAMEWORK_SHA_PROJECTION_TARGETS"]
            if item.relative_path == PATH)


class FrameworkSourceAdoptionTests(unittest.TestCase):
    def test_existing_pin_is_preserved_until_the_official_update(self):
        text = (ROOT / PATH).read_text()
        self.assertTrue(any(name + "/" in text for name in (OLD, NEW)))
        self.assertEqual(SYNC["_render_framework_workflow"](
            SPEC, text, CURRENT_SHA, CURRENT_SHA), text)

    def test_explicit_source_update_changes_only_registered_identity_fields(self):
        text = (ROOT / PATH).read_text()
        actual = SYNC["_render_framework_workflow"](
            SPEC, text, CURRENT_SHA, NEXT_SHA, repository=NEW)
        self.assertEqual(actual, text.replace(OLD + "/", NEW + "/").replace(CURRENT_SHA, NEXT_SHA))
        self.assertEqual(SYNC["_render_framework_workflow"](
            SPEC, actual, NEXT_SHA, NEXT_SHA), actual)
        for owner in ("unreviewed/ModSecurity-native-test-framework", NEW + "-other"):
            with self.subTest(owner=owner), self.assertRaises(ValueError):
                SYNC["_render_framework_workflow"](
                    SPEC, text, CURRENT_SHA, NEXT_SHA, repository=owner)
        changed_pin = text.replace(CURRENT_SHA, NEXT_SHA, 1)
        with self.assertRaises(ValueError):
            SYNC["_render_framework_workflow"](
                SPEC, changed_pin, CURRENT_SHA, NEXT_SHA,
                repository=NEW)

    def test_submodule_configuration_admits_only_reviewed_exact_urls(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            path = root / ".gitmodules"
            prefix = ('[submodule "modules/ModSecurity-test-Framework"]\n'
                      'path = modules/ModSecurity-test-Framework\n')
            for name in (OLD, NEW):
                path.write_text(prefix + f"url = https://github.com/{name}.git\n")
                self.assertEqual(SYNC["_configured_framework_repository"](root), name)
            for suffix in ("url = https://github.com/unreviewed/framework.git\n",
                           f"url = https://github.com/{NEW}.git\nurl = https://github.com/{OLD}.git\n"):
                path.write_text(prefix + suffix)
                with self.assertRaises(ValueError):
                    SYNC["_configured_framework_repository"](root)

    def test_real_source_configuration_selects_the_native_repository(self):
        self.assertEqual(SYNC["_configured_framework_repository"](ROOT), NEW)


if __name__ == "__main__":
    unittest.main()
