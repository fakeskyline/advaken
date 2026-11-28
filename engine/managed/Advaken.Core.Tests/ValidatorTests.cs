using System;
using System.IO;
using Advaken.Core;
using Xunit;
namespace Advaken.Core.Tests;
public class ValidatorTests { [Fact] public void MissingManifestReported(){var d=Path.Combine(Path.GetTempPath(),Guid.NewGuid().ToString());Directory.CreateDirectory(d);try{var r=ProjectValidator.Validate(d);Assert.False(r.IsValid);Assert.Contains(r.Issues,i=>i.Code=="manifest.missing");}finally{Directory.Delete(d,true);}}}
