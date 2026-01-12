
  function validateAndSaveCoefficient(base, year) {
      if (base < 1.0 || base > 3.0) {
          return "Lỗi: Hệ số bằng cấp sai miền"; 
      }
      
     if (year < 0 || year > 40) {
         return "Lỗi: Thâm niên sai miền";
     }

     let total = base + (year * 0.1);
     if (total > 5.0) {
         return "Lỗi: Vượt quá hệ số trần 5.0";
     }

     saveToDatabase(base, year, total);
     return "Thành công: " + total;
 }