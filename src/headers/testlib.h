#pragma once

/*
 * Copyright (c) 2005-2026
 * Modified for JOTEST: checker-only port with JOT streams and verdicts.
 * Based on https://github.com/MikeMirzayanov/testlib (testlib.h).
 */

/*
 * Mike Mirzayanov
 *
 * This material is provided "as is", with absolutely no warranty expressed
 * or implied. Any use is at your own risk.
 *
 * Permission to use or copy this software for any purpose is hereby granted
 * without fee, provided the above notices are retained on all copies.
 * Permission to modify the code and to distribute modified code is granted,
 * provided the above notices are retained, and a notice that the code was
 * modified is included with the above copyright notice.
 *
 */

#ifndef _TESTLIB_H_
#define _TESTLIB_H_

#include "testlib/checker.h"
#include "testlib/numbers.h"
#include "testlib/text.h"


#undef __testlib_readMany
#undef FMT_TO_RESULT

void registerTestlibCmd(int argc, char *argv[]) {
  testlibFinalizeGuard.registered = true;
  testlibMode = _checker;
  checker.initialize();
  __testlib_set_testset_and_group(argc, argv);
  if (!getTestset().empty())
    checker.setTestset(getTestset().c_str());
  checker.setGroup(getGroup().c_str());

  // JOT supplies the three streams directly, without filesystem arguments.
  inf.init(0, _input);
  ouf.init(1, _output);
  ouf.skipBom();
  ans.init(2, _answer);
}

// Legacy positional file/report names have no meaning on the JOT backend.
void registerTestlib(int argc = 0, ...) {
  if (argc != 0 && (argc < 3 || argc > 5))
    quit(_fail, "Expected input, output and answer file names");
  registerTestlibCmd(0, nullptr);
}

#endif
